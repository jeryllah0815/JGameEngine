#pragma once

#include <volk.h>

namespace Core
{
    class VulkanDevice;

    namespace Vulkan::Utility
    {
        void CopyBuffer(
            VulkanDevice& device,
            VkBuffer source,
            VkBuffer destination,
            VkDeviceSize size,
            VkPipelineStageFlags destinationStage,
            VkAccessFlags destinationAccess);

        void CopyBufferToImage(
            VkCommandBuffer commandBuffer,
            VkBuffer source, 
            VkImage destination, 
            uint32_t width, 
            uint32_t height);

        uint32_t FindMemoryType(
            VkPhysicalDevice physicalDevice,
            uint32_t typeFilter,
            VkMemoryPropertyFlags properties);
    }
}