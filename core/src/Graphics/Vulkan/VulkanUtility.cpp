#include "pch.h"
#include "VulkanUtility.h"
#include "VulkanCommandBuffer.h"
#include "VulkanDevice.h"
#include "Debug/Assert.h"

namespace Core::Vulkan::Utility
{
    void SubmitImmediate(VulkanDevice& device, const std::function<void(VkCommandBuffer)>& record)
    {
        const auto& families = device.GetQueueFamilies();

        ENGINE_CORE_ASSERT(families.graphicsFamily.has_value(),
                           "Immediate submission requires a graphics queue family!");

        VulkanCommandBuffer commands(device.GetLogicalDevice(), families.graphicsFamily.value());

        const VkCommandBuffer commandBuffer = commands.GetHandle();

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        VkResult result = vkBeginCommandBuffer(commandBuffer, &beginInfo);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to begin immediate command buffer!");

        record(commandBuffer);

        result = vkEndCommandBuffer(commandBuffer);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to end immediate command buffer!");

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        const VkQueue queue = device.GetGraphicsQueue();

        result = vkQueueSubmit(queue, 1, &submitInfo, VK_NULL_HANDLE);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to submit immediate commands!");

        result = vkQueueWaitIdle(queue);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to wait for immediate submission!");
    }

    void CopyBuffer(VulkanDevice& device,
                    VkBuffer source,
                    VkBuffer destination,
                    VkDeviceSize size,
                    VkPipelineStageFlags destinationStage,
                    VkAccessFlags destinationAccess)
    {
        ENGINE_CORE_ASSERT(size > 0, "Copy size must be nonzero!");

        SubmitImmediate(device,
                        [&](VkCommandBuffer commandBuffer)
                        {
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

                            vkCmdPipelineBarrier(commandBuffer,
                                                 VK_PIPELINE_STAGE_TRANSFER_BIT,
                                                 destinationStage,
                                                 0,
                                                 0,
                                                 nullptr,
                                                 1,
                                                 &barrier,
                                                 0,
                                                 nullptr);
                        });
    }

    void CopyBufferToImage(
        VkCommandBuffer commandBuffer, VkBuffer source, VkImage destination, uint32_t width, uint32_t height)
    {
        ENGINE_CORE_ASSERT(commandBuffer != VK_NULL_HANDLE && source != VK_NULL_HANDLE && destination != VK_NULL_HANDLE,
                           "Buffer-to-image copy requires valid handles!");

        ENGINE_CORE_ASSERT(width > 0 && height > 0, "Image copy dimensions must be greater than zero!");

        VkBufferImageCopy region{};
        region.bufferOffset = 0;
        region.bufferRowLength = 0;
        region.bufferImageHeight = 0;

        region.imageSubresource.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        region.imageSubresource.mipLevel = 0;
        region.imageSubresource.baseArrayLayer = 0;
        region.imageSubresource.layerCount = 1;

        region.imageOffset = {0, 0, 0};
        region.imageExtent = {width, height, 1};

        vkCmdCopyBufferToImage(commandBuffer, source, destination, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region);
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
