#pragma once

#include <volk.h>
#include "Core/base.h"
#include "VulkanCommandBuffer.h"

namespace Core
{
    class VulkanFrameResource
    {
    public:
        VulkanFrameResource(VkDevice device, uint32_t graphicsQueueFamily);
        ~VulkanFrameResource();

        void WaitUntilAvailable() const;
        void ResetFence();

        VulkanFrameResource(const VulkanFrameResource&) = delete;
        VulkanFrameResource& operator=(const VulkanFrameResource&) = delete;

        VkCommandBuffer GetCommandBuffer() const { return m_CommandBuffer->GetHandle(); }
        VkFence GetFrameFence() const { return m_FrameFence; }
        VkSemaphore GetImageAvailableSemaphore() const { return m_imageAvailableSemaphore; }
    private:
        void CreateSyncObjects();
        void DestroySyncObjects();
    private:
        VkDevice m_Device;

        Unique<VulkanCommandBuffer> m_CommandBuffer;
        VkFence m_FrameFence = VK_NULL_HANDLE;
        VkSemaphore m_imageAvailableSemaphore = VK_NULL_HANDLE;
    };
}