#include "pch.h"
#include "VulkanRenderTarget.h"

#include <array>
#include <span>

#include "VulkanDevice.h"

namespace Core
{
    VulkanRenderTarget::VulkanRenderTarget(VulkanDevice& device,
                                           VkRenderPass renderPass,
                                           VkExtent2D extent,
                                           const VulkanRenderTargetSpecification& specification)
    {
        ENGINE_CORE_ASSERT(renderPass != VK_NULL_HANDLE, "Render target requires a valid render pass!");

        ENGINE_CORE_ASSERT(specification.DepthFormat != VK_FORMAT_UNDEFINED, "Render target requires a depth format!");

        const VkDevice logicalDevice = device.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = device.GetPhysicalDevice();

        m_ColorTexture =
            VulkanTexture2D::CreateColorAttachment(device, extent.width, extent.height, specification.ColorFormat);

        m_DepthImage = CreateUnique<VulkanImage>(logicalDevice,
                                                 physicalDevice,
                                                 extent.width,
                                                 extent.height,
                                                 specification.DepthFormat,
                                                 VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                                                 VK_IMAGE_ASPECT_DEPTH_BIT,
                                                 1,
                                                 specification.Samples);

        std::array<VkImageView, 3> attachments{};
        uint32_t attachmentCount = 2;

        if (specification.Samples != VK_SAMPLE_COUNT_1_BIT)
        {
            m_MSAAColorImage = CreateUnique<VulkanImage>(logicalDevice,
                                                         physicalDevice,
                                                         extent.width,
                                                         extent.height,
                                                         specification.ColorFormat,
                                                         VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
                                                         VK_IMAGE_ASPECT_COLOR_BIT,
                                                         1,
                                                         specification.Samples);

            attachments[0] = m_MSAAColorImage->GetView();
            attachments[1] = m_DepthImage->GetView();
            attachments[2] = m_ColorTexture->GetImageView();
            attachmentCount = 3;
        }
        else
        {
            attachments[0] = m_ColorTexture->GetImageView();
            attachments[1] = m_DepthImage->GetView();
        }

        m_Framebuffer = CreateUnique<VulkanFramebuffer>(
            logicalDevice, renderPass, std::span<const VkImageView>{attachments.data(), attachmentCount}, extent);
    }

    VulkanRenderTarget::~VulkanRenderTarget() = default;
}
