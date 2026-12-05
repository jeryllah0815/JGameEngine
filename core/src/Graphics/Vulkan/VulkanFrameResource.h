#pragma once

#include <volk.h>
#include "Core/base.h"
#include "VulkanCommandBuffer.h"
#include "VulkanFramebuffer.h"

namespace Core
{
    class VulkanFrameResource
    {
    public:
        VulkanFrameResource(VkDevice device, uint32_t graphicsQueueFamily);
        ~VulkanFrameResource();

        VulkanFrameResource(const VulkanFrameResource&) = delete;
        VulkanFrameResource& operator=(const VulkanFrameResource&) = delete;

        VkCommandBuffer GetCommandBuffer() const { return m_CommandBuffer->GetHandle(); }

    private:
        VkDevice m_Device;
        Unique<VulkanCommandBuffer> m_CommandBuffer;
    };
}