#pragma once

#include <volk.h>

namespace Core
{
    class VulkanDevice;

    namespace Vulkan::Utility
    {
        void CopyVertexBuffer(
            VulkanDevice& device,
            VkBuffer source,
            VkBuffer destination,
            VkDeviceSize size);
    }
}