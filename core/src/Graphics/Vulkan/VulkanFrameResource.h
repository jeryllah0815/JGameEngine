#pragma once

#include <volk.h>
#include "Core/base.h"
#include "VulkanCommandBuffer.h"
#include "VulkanBuffer.h"
#include "Graphics/UniformBufferObject.h"

namespace Core
{
    class VulkanFrameResource
    {
    public:
        VulkanFrameResource(VkDevice device,
                            VkPhysicalDevice physicalDevice,
                            uint32_t graphicsQueueFamily,
                            VkDescriptorSetLayout descriptorLayout);
        ~VulkanFrameResource();

        void WaitUntilAvailable() const;
        void ResetFence();
        void UpdateUniformBuffer(const UniformBufferObject& data);

        VkCommandBuffer GetCommandBuffer() const { return m_CommandBuffer->GetHandle(); }
        VkFence GetFrameFence() const { return m_FrameFence; }
        VkSemaphore GetImageAvailableSemaphore() const { return m_ImageAvailableSemaphore; }
        VkDescriptorSet GetDescriptorSet() const { return m_DescriptorSet; }

        VulkanFrameResource(const VulkanFrameResource&) = delete;
        VulkanFrameResource& operator=(const VulkanFrameResource&) = delete;

    private:
        void CreateSyncObjects();
        void DestroySyncObjects();
        void CreateDescriptor(VkDescriptorSetLayout layout);

    private:
        VkDevice m_Device;

        Unique<VulkanCommandBuffer> m_CommandBuffer;
        Unique<VulkanBuffer> m_UniformBuffer;

        VkFence m_FrameFence = VK_NULL_HANDLE;
        VkSemaphore m_ImageAvailableSemaphore = VK_NULL_HANDLE;

        VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
        VkDescriptorSet m_DescriptorSet = VK_NULL_HANDLE;
    };
}
