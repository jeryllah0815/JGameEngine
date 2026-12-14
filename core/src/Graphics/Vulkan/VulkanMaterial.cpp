#include "pch.h"
#include "VulkanMaterial.h"
#include "Debug/Assert.h"
namespace Core
{
    VulkanMaterial::VulkanMaterial(
        VkDevice device,
        VkDescriptorSetLayout layout,
        VkImageView imageView,
        VkSampler sampler,
        const MaterialProperties& properties)
        : Material(properties)
        , m_Device(device)
    {
        ENGINE_CORE_ASSERT(
            device != VK_NULL_HANDLE &&
            layout != VK_NULL_HANDLE &&
            imageView != VK_NULL_HANDLE &&
            sampler != VK_NULL_HANDLE,
            "Material requires valid Vulkan resources!");

        ENGINE_CORE_ASSERT(
            properties.SpecularStrength >= 0.0f,
            "Material specular strength must be nonnegative!");

        ENGINE_CORE_ASSERT(
            properties.Shininess > 0.0f,
            "Material shininess must be positive!");

        VkDescriptorPoolSize poolSize{};
        poolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        poolSize.descriptorCount = 1;

        VkDescriptorPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
        poolInfo.poolSizeCount = 1;
        poolInfo.pPoolSizes = &poolSize;
        poolInfo.maxSets = 1;

        VkResult result = vkCreateDescriptorPool(
            m_Device, 
            &poolInfo, 
            nullptr, 
            &m_DescriptorPool);  
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create material descriptor pool!");

        VkDescriptorSetAllocateInfo allocateInfo{};
        allocateInfo.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        allocateInfo.descriptorPool = m_DescriptorPool;
        allocateInfo.descriptorSetCount = 1;
        allocateInfo.pSetLayouts = &layout;

        result = vkAllocateDescriptorSets(m_Device, &allocateInfo, &m_DescriptorSet);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to allocte material descriptor set!");

        VkDescriptorImageInfo imageInfo{};
        imageInfo.imageView = imageView;
        imageInfo.sampler = sampler;
        imageInfo.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet = m_DescriptorSet;
        write.dstBinding = 0;
        write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        write.descriptorCount = 1;
        write.pImageInfo = &imageInfo;

        vkUpdateDescriptorSets(m_Device, 1, &write, 0, nullptr);
    }

    VulkanMaterial::~VulkanMaterial()
    {
        if (m_DescriptorPool != VK_NULL_HANDLE)
        {
            vkDestroyDescriptorPool(
                m_Device,
                m_DescriptorPool,
                nullptr);
        }
    }
}