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
    }
}