#pragma once

#include "Core/base.h"
#include "Graphics/Texture2D.h"
#include "VulkanImage.h"

namespace Core
{
    // Forward Declaration
    class VulkanDevice;
    struct ImageData;

    class VulkanTexture2D : public Texture2D
    {
    public:
        VulkanTexture2D(VkDevice device,
                        Unique<VulkanImage> image,
                        float anisotropy,
                        VkSamplerAddressMode addressMode = VK_SAMPLER_ADDRESS_MODE_REPEAT);
        ~VulkanTexture2D() override;

        static Unique<VulkanTexture2D> Create(VulkanDevice& device,
                                              const ImageData& imageData,
                                              TextureColorSpace colorSpace);
        static Unique<VulkanTexture2D> CreateColorAttachment(VulkanDevice& device,
                                                             uint32_t width,
                                                             uint32_t height,
                                                             VkFormat format);

        uint32_t GetWidth() const override { return m_Image->GetWidth(); }
        uint32_t GetHeight() const override { return m_Image->GetHeight(); }
        VkImageView GetImageView() const { return m_Image->GetView(); }
        VkSampler GetSampler() const { return m_Sampler; }

        VulkanTexture2D(const VulkanTexture2D&) = delete;
        VulkanTexture2D& operator=(const VulkanTexture2D&) = delete;
        VulkanTexture2D(VulkanTexture2D&&) = delete;
        VulkanTexture2D& operator=(VulkanTexture2D&&) = delete;

    private:
        void CreateSampler(float anisotropy, VkSamplerAddressMode addressMode);

    private:
        VkDevice m_Device = VK_NULL_HANDLE;

        Unique<VulkanImage> m_Image;
        VkSampler m_Sampler = VK_NULL_HANDLE;
    };
}
