#pragma once

#include <volk.h>

#include "Graphics/Material.h"

namespace Core
{
    class VulkanMaterial final : public Material
    {
    public:
        VulkanMaterial(VkDevice device,
                       VkDescriptorSetLayout layout,
                       VkImageView imageView,
                       VkSampler sampler,
                       VkImageView normalImageView,
                       VkSampler normalSampler,
                       const MaterialProperties& properties);

        ~VulkanMaterial() override;

        VkDescriptorSet GetDescriptorSet() const { return m_DescriptorSet; }

        VulkanMaterial(const VulkanMaterial&) = delete;
        VulkanMaterial& operator=(const VulkanMaterial&) = delete;
        VulkanMaterial(VulkanMaterial&&) = delete;
        VulkanMaterial& operator=(VulkanMaterial&&) = delete;

    private:
        VkDevice m_Device = VK_NULL_HANDLE;
        VkDescriptorPool m_DescriptorPool = VK_NULL_HANDLE;
        VkDescriptorSet m_DescriptorSet = VK_NULL_HANDLE;
    };
}
