#pragma once
#include <span>
#include <volk.h>

#include "Graphics/Framebuffer.h"

namespace Core
{
    class VulkanFramebuffer : public Framebuffer
    {
    public:
        VulkanFramebuffer(VkDevice device,
                          VkRenderPass renderPass,
                          std::span<const VkImageView> attachments,
                          VkExtent2D extent);
        ~VulkanFramebuffer() override;

        uint32_t GetWidth() const override { return m_Extent.width; }
        uint32_t GetHeight() const override { return m_Extent.height; }
        VkFramebuffer GetHandle() const { return m_Framebuffer; }

        VulkanFramebuffer(const VulkanFramebuffer&) = delete;
        VulkanFramebuffer& operator=(const VulkanFramebuffer&) = delete;

    private:
        VkDevice m_Device = VK_NULL_HANDLE;
        VkFramebuffer m_Framebuffer = VK_NULL_HANDLE;
        VkExtent2D m_Extent{};
    };
}
