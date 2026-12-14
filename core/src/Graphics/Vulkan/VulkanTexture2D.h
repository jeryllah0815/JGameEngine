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
        static Unique<VulkanTexture2D> Create(
            VulkanDevice& device, 
            const ImageData& imageData,
            TextureColorSpace colorSpace);
    public:
        VulkanTexture2D(VkDevice device, Unique<VulkanImage> image, float anisotropy);
        ~VulkanTexture2D() override;

        VulkanTexture2D(const VulkanTexture2D&) = delete;
        VulkanTexture2D& operator=(const VulkanTexture2D&) = delete;

        VulkanTexture2D(VulkanTexture2D&&) = delete;
        VulkanTexture2D& operator=(VulkanTexture2D&&) = delete;
    
        VkImageView GetImageView() const { return m_Image->GetView(); }
        VkSampler GetSampler() const { return m_Sampler; }
        uint32_t GetWidth() const override { return m_Image->GetWidth(); }
        uint32_t GetHeight() const override { return m_Image->GetHeight(); }
    private:
        void CreateSampler(float anisotropy);
    private:
        VkDevice m_Device = VK_NULL_HANDLE;

        Unique<VulkanImage> m_Image;
        VkSampler m_Sampler = VK_NULL_HANDLE;
    };
}