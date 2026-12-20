#include "pch.h"
#include "VulkanMaterial.h"
#include "Debug/Assert.h"

#include <array>
#include <cmath>

namespace Core
{
    VulkanMaterial::VulkanMaterial(
        VkDevice device,
        VkDescriptorSetLayout layout,
        VkImageView imageView,
        VkSampler sampler,
        VkImageView normalImageView,
        VkSampler normalSampler,
        const MaterialProperties& properties)
        : Material(properties)
        , m_Device(device)
    {
        ENGINE_CORE_ASSERT(
            device != VK_NULL_HANDLE &&
            layout != VK_NULL_HANDLE &&
            imageView != VK_NULL_HANDLE &&
            sampler != VK_NULL_HANDLE &&
            normalImageView != VK_NULL_HANDLE &&
            normalSampler != VK_NULL_HANDLE,
            "Material requires valid Vulkan resources!");

        ENGINE_CORE_ASSERT(
            std::isfinite(properties.SpecularStrength) &&
            properties.SpecularStrength >= 0.0f,
            "Material specular strength must be finite and nonnegative!");

        ENGINE_CORE_ASSERT(
            std::isfinite(properties.Shininess) &&
            properties.Shininess > 0.0f,
            "Material shininess must be finite and positive!");

        ENGINE_CORE_ASSERT(
            std::isfinite(properties.NormalStrength) &&
            properties.NormalStrength >= 0.0f,
            "Material normal strength must be finite and nonnegative!");

        VkDescriptorPoolSize poolSize{};
        poolSize.type = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
        poolSize.descriptorCount = 2;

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
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to allocate material descriptor set!");
        
        std::array<VkDescriptorImageInfo, 2> imageInfos{};

        imageInfos[0].imageView = imageView;
        imageInfos[0].sampler = sampler;
        imageInfos[0].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        imageInfos[1].imageView = normalImageView;
        imageInfos[1].sampler = normalSampler;
        imageInfos[1].imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;

        std::array<VkWriteDescriptorSet, 2> writes{};
        for (uint32_t binding = 0; binding < static_cast<uint32_t>(writes.size()); binding++)
        {
            auto& write = writes[binding];

            write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
            write.dstSet = m_DescriptorSet;
            write.dstBinding = binding;
            write.descriptorType = VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
            write.descriptorCount = 1;
            write.pImageInfo = &imageInfos[binding];
        }

        vkUpdateDescriptorSets(
            m_Device, 
            static_cast<uint32_t>(writes.size()), 
            writes.data(), 
            0, 
            nullptr);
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