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
        VulkanFrameResource(
            VkDevice device, 
            VkPhysicalDevice physicalDevice, 
            uint32_t graphicsQueueFamily, 
            VkDescriptorSetLayout descriptorLayout,
            VkDescriptorSetLayout textureLayout);
        ~VulkanFrameResource();

        void WaitUntilAvailable() const;
        void ResetFence();
        void UpdateUniformBuffer(const UniformBufferObject& data);
        void UpdateTextureDescriptor(VkImageView imageView, VkSampler sampler);

        VulkanFrameResource(const VulkanFrameResource&) = delete;
        VulkanFrameResource& operator=(const VulkanFrameResource&) = delete;

        VkCommandBuffer GetCommandBuffer() const { return m_CommandBuffer->GetHandle(); }
        VkFence GetFrameFence() const { return m_FrameFence; }
        VkSemaphore GetImageAvailableSemaphore() const { return m_imageAvailableSemaphore; }
        VkBuffer GetUniformBuffer() const { return m_UniformBuffer->GetHandle(); }
        VkDescriptorSet GetDescriptorSet() const { return m_DescriptorSet; }
        VkDescriptorSet GetTextureDescriptorSet() const { return m_TextureDescriptorSet; }
    private:
        void CreateSyncObjects();
        void DestroySyncObjects();
        void CreateDescriptor(VkDescriptorSetLayout layout, VkDescriptorSetLayout textureLayout);
    private:
        VkDevice m_Device;

        Unique<VulkanCommandBuffer> m_CommandBuffer;
        VkFence m_FrameFence = VK_NULL_HANDLE;
        VkSemaphore m_imageAvailableSemaphore = VK_NULL_HANDLE;
        Unique<VulkanBuffer> m_UniformBuffer;

        VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
        VkDescriptorSet m_DescriptorSet = VK_NULL_HANDLE;
        VkDescriptorSet m_TextureDescriptorSet = VK_NULL_HANDLE;
    };
}