#include "pch.h"
#include "VulkanUtility.h"
#include "VulkanCommandBuffer.h"
#include "VulkanDevice.h"
#include "Debug/Assert.h"

namespace Core::Vulkan::Utility
{
    void CopyBuffer(
        VulkanDevice& device,
        VkBuffer source,
        VkBuffer destination,
        VkDeviceSize size,
        VkPipelineStageFlags destinationStage,
        VkAccessFlags destinationAccess)
    {
        ENGINE_CORE_ASSERT(size > 0, "Copy size must be nonzero!");
        const auto families = device.FindQueueFamilies(device.GetPhysicalDevice());

        VulkanCommandBuffer commands(device.GetLogicalDevice(), families.graphicsFamily.value());
        const VkCommandBuffer commandBuffer = commands.GetHandle();

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        VkResult result = vkBeginCommandBuffer(commandBuffer, &beginInfo);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to begin buffer-copy commands!");

        VkBufferCopy region{};
        region.srcOffset = 0;
        region.dstOffset = 0;
        region.size = size;

        vkCmdCopyBuffer(commandBuffer, source, destination, 1, &region);

        VkBufferMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = destinationAccess;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.buffer = destination;
        barrier.offset = 0;
        barrier.size = size;

        vkCmdPipelineBarrier(
            commandBuffer, 
            VK_PIPELINE_STAGE_TRANSFER_BIT,
            destinationStage,
            0, 0, nullptr, 1, &barrier, 0, nullptr);
            
        result = vkEndCommandBuffer(commandBuffer);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to end buffer-copy commands!");

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;
        
        const VkQueue queue = device.GetGraphicsQueue();
        result = vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to submit buffer-copy commands");
        
        result = vkQueueWaitIdle(queue);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to wait for buffer copy!");
    }

    uint32_t FindMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties)
    {
        VkPhysicalDeviceMemoryProperties memProperties{};
        vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
        {
            const bool compatibleType = (typeFilter & (1u << i)) != 0;

            const bool hasRequiredProperties = (memProperties.memoryTypes[i].propertyFlags & properties) == properties;

            if (compatibleType && hasRequiredProperties)
                return i;

        }

        ENGINE_CORE_ASSERT(false, "failed to find suitable memory type");
        std::abort();
    }
}