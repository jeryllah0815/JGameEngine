#pragma once

#include "Core/base.h"
#include "VulkanFramebuffer.h"
#include "VulkanImage.h"
#include "VulkanTexture2D.h"

namespace Core
{
    class VulkanDevice;

    struct VulkanRenderTargetSpecification
    {
        VkFormat ColorFormat = VK_FORMAT_R8G8B8A8_SRGB;
        VkFormat DepthFormat = VK_FORMAT_UNDEFINED;
        VkSampleCountFlagBits Samples = VK_SAMPLE_COUNT_1_BIT;
    };

    class VulkanRenderTarget
    {
    public:
        VulkanRenderTarget(VulkanDevice& device,
                           VkRenderPass renderPass,
                           VkExtent2D extent,
                           const VulkanRenderTargetSpecification& specification);

        ~VulkanRenderTarget();

        VkFramebuffer GetFramebuffer() const { return m_Framebuffer->GetHandle(); }
        const VulkanTexture2D& GetColorTexture() const { return *m_ColorTexture; }

        VulkanRenderTarget(const VulkanRenderTarget&) = delete;
        VulkanRenderTarget& operator=(const VulkanRenderTarget&) = delete;
        VulkanRenderTarget(VulkanRenderTarget&&) = delete;
        VulkanRenderTarget& operator=(VulkanRenderTarget&&) = delete;

    private:
        Unique<VulkanTexture2D> m_ColorTexture;
        Unique<VulkanImage> m_MSAAColorImage;
        Unique<VulkanImage> m_DepthImage;

        Unique<VulkanFramebuffer> m_Framebuffer;
    };
}
