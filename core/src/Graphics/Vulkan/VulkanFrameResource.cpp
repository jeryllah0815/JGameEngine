#include "VulkanFrameResource.h"
#include <array>

namespace Core
{
    VulkanFrameResource::VulkanFrameResource(
        VkDevice device, 
        VkPhysicalDevice physicalDevice, 
        uint32_t graphicsQueueFamily, 
        VkDescriptorSetLayout descriptorLayout,
        VkDescriptorSetLayout textureLayout)
    : m_Device(device)
    {
        m_CommandBuffer = CreateUnique<VulkanCommandBuffer>(device, graphicsQueueFamily);
        ENGINE_LOG_INFO("CommandPool and Buffer Created!");
        
        CreateSyncObjects();

        m_UniformBuffer = CreateUnique<VulkanBuffer>(
            device,
            physicalDevice,
            sizeof(UniformBufferObject),
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        );

        CreateDescriptor(descriptorLayout, textureLayout);
    }

    VulkanFrameResource::~VulkanFrameResource()
    {
        if (m_DescriptorPool != VK_NULL_HANDLE)
        {
            vkDestroyDescriptorPool(m_Device, m_DescriptorPool, nullptr);
            m_DescriptorPool = VK_NULL_HANDLE;
            m_DescriptorSet = VK_NULL_HANDLE;
            m_TextureDescriptorSet = VK_NULL_HANDLE;
        }    

        m_UniformBuffer.reset();
        DestroySyncObjects();
        m_CommandBuffer.reset();
    }

    void VulkanFrameResource::WaitUntilAvailable() const
    {
        VkResult res = vkWaitForFences(m_Device, 1, &m_FrameFence, VK_TRUE, UINT64_MAX);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to wait for frame fence!");
    }

    void VulkanFrameResource::ResetFence()
    {
        VkResult res = vkResetFences(m_Device, 1, &m_FrameFence);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to reset frame fence!");
    }

    void VulkanFrameResource::UpdateUniformBuffer(const UniformBufferObject& data)
    {
        m_UniformBuffer->Upload(&data, sizeof(data));
    }

    void VulkanFrameResource::UpdateTextureDescriptor(VkImageView imageView, VkSampler sampler)
    {
        ENGINE_CORE_ASSERT(
            imageView != VK_NULL_HANDLE &&
            sampler != VK_NULL_HANDLE,
            "Texture descriptor requires valid image and sampler!");

        VkDescriptorImageInfo imageInfo{};
        imageInfo.imageView = imageView;
        imageInfo.sampler = sampler;
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet = m_TextureDescriptorSet;
        write.dstBinding = 0;
        write.dstArrayElement = 0;
        write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        write.descriptorCount = 1;
        write.pImageInfo = &imageInfo;

        vkUpdateDescriptorSets(m_Device, 1, &write, 0, nullptr);
    }

    void VulkanFrameResource::CreateSyncObjects()
    {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkResult res = vkCreateSemaphore(m_Device, &semaphoreInfo, nullptr, &m_imageAvailableSemaphore);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to create Image-available Semaphore!");

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        res = vkCreateFence(m_Device, &fenceInfo, nullptr, &m_FrameFence);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to create Frame Fence!");

        ENGINE_LOG_INFO("VulkanFrameResource: Frame Sync Object Created!");
    }

    void VulkanFrameResource::DestroySyncObjects()
    {
        if (m_imageAvailableSemaphore != VK_NULL_HANDLE)
        {
            vkDestroySemaphore(m_Device, m_imageAvailableSemaphore, nullptr);
            m_imageAvailableSemaphore = VK_NULL_HANDLE;
        }

        if (m_FrameFence != VK_NULL_HANDLE)
        {
            vkDestroyFence(m_Device, m_FrameFence, nullptr);
            m_FrameFence = VK_NULL_HANDLE;
        }
    }

    void VulkanFrameResource::CreateDescriptor(VkDescriptorSetLayout layout, VkDescriptorSetLayout textureLayout)
    {
        ENGINE_CORE_ASSERT(layout != VK_NULL_HANDLE && textureLayout != VK_NULL_HANDLE, "Frame descriptors require a valid layout");

        std::array<VkDescriptorPoolSize, 2> poolSizes{};
        poolSizes[0].type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        poolSizes[0].descriptorCount = 1;
        poolSizes[1].type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        poolSizes[1].descriptorCount = 1;

        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = static_cast<uint32_t>(poolSizes.size());
        poolInfo.pPoolSizes = poolSizes.data();
        poolInfo.maxSets = 2;

        VkResult result = vkCreateDescriptorPool(m_Device, &poolInfo, nullptr, &m_DescriptorPool);  
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create frame descriptor pool!");

        const std::array<VkDescriptorSetLayout, 2> layouts = {
            layout,
            textureLayout
        };
        std::array<VkDescriptorSet, 2> sets{};

        VkDescriptorSetAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        allocateInfo.descriptorPool = m_DescriptorPool;
        allocateInfo.descriptorSetCount = static_cast<uint32_t>(layouts.size());
        allocateInfo.pSetLayouts = layouts.data();

        result = vkAllocateDescriptorSets(m_Device, &allocateInfo, sets.data());
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to allocte frame descriptor set!");

        m_DescriptorSet = sets[0];
        m_TextureDescriptorSet = sets[1];

        VkDescriptorBufferInfo bufferInfo{};
        bufferInfo.buffer = m_UniformBuffer->GetHandle();
        bufferInfo.offset = 0;
        bufferInfo.range = sizeof(UniformBufferObject);

        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet = m_DescriptorSet;
        write.dstBinding = 0;
        write.dstArrayElement = 0;
        write.descriptorType = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
        write.descriptorCount = 1;
        write.pBufferInfo = &bufferInfo;

        vkUpdateDescriptorSets(m_Device, 1, &write, 0, nullptr);
    }
}