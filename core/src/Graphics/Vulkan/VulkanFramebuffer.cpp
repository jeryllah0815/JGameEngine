#include "pch.h"
#include "VulkanFramebuffer.h"

#include "Core/base.h"

namespace Core
{
    VulkanFramebuffer::VulkanFramebuffer(VkDevice device,
                                         VkRenderPass renderPass,
                                         std::span<const VkImageView> attachments,
                                         VkExtent2D extent)
        : m_Device(device)
        , m_Extent(extent)
    {
        VkFramebufferCreateInfo framebufferInfo{};
        framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferInfo.renderPass = renderPass;
        framebufferInfo.attachmentCount = static_cast<uint32_t>(attachments.size());
        framebufferInfo.pAttachments = attachments.data();
        framebufferInfo.width = m_Extent.width;
        framebufferInfo.height = m_Extent.height;
        framebufferInfo.layers = 1;

        if (vkCreateFramebuffer(m_Device, &framebufferInfo, nullptr, &m_Framebuffer) != VK_SUCCESS)
            ENGINE_CORE_ASSERT(false, "Failed to create framebuffer!");
    }

    VulkanFramebuffer::~VulkanFramebuffer()
    {
        if (m_Framebuffer != VK_NULL_HANDLE)
        {
            vkDestroyFramebuffer(m_Device, m_Framebuffer, nullptr);
            m_Framebuffer = VK_NULL_HANDLE;
        }
    }
}
