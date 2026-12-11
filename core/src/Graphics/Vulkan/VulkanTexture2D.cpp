#include "pch.h"
#include "VulkanTexture2D.h"

#include <utility>

namespace Core
{
    VulkanTexture2D::VulkanTexture2D(
        VkDevice device,
        Unique<VulkanImage> image)
        : m_Device(device),
          m_Image(std::move(image))
    {
        ENGINE_CORE_ASSERT(
            m_Device != VK_NULL_HANDLE,
            "Texture requires a valid device!");

        ENGINE_CORE_ASSERT(
            m_Image != nullptr,
            "Texture requires an image!");

        CreateSampler();
    }

    VulkanTexture2D::~VulkanTexture2D()
    {
        if (m_Sampler != VK_NULL_HANDLE)
            vkDestroySampler(m_Device, m_Sampler, nullptr);
    }

    void VulkanTexture2D::CreateSampler()
    {  
        VkSamplerCreateInfo samplerInfo{};
        samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        samplerInfo.magFilter = VK_FILTER_LINEAR;
        samplerInfo.minFilter = VK_FILTER_LINEAR;

        samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_REPEAT;
        samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_REPEAT;
        samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_REPEAT;

        samplerInfo.anisotropyEnable = VK_FALSE;
        samplerInfo.maxAnisotropy = 1.0f;
        
        samplerInfo.compareEnable = VK_FALSE;
        samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;

        samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_NEAREST;
        samplerInfo.mipLodBias = 0.0f;
        samplerInfo.minLod = 0.0f;
        samplerInfo.maxLod = 0.0f;

        samplerInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK;
        samplerInfo.unnormalizedCoordinates = VK_FALSE;

        const VkResult result = vkCreateSampler(m_Device, &samplerInfo, nullptr, &m_Sampler);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create texture sampler!");

    }
}