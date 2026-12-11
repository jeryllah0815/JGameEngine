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

        uint32_t FindMemoryType(
            VkPhysicalDevice physicalDevice,
            uint32_t typeFilter,
            VkMemoryPropertyFlags properties);
    }
}