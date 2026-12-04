#pragma once
#include "Graphics/Framebuffer.h"
#include <volk.h>

namespace Core
{
    class VulkanFramebuffer : public Framebuffer
    {
    public:
        VulkanFramebuffer(VkDevice device, VkRenderPass renderPass, VkImageView attachment, VkExtent2D extent);
        ~VulkanFramebuffer() override;

        // Prevents copying
        VulkanFramebuffer(const VulkanFramebuffer&) = delete;
        VulkanFramebuffer& operator=(const VulkanFramebuffer&) = delete;

        uint32_t GetWidth() const override { return m_Extent.width; }
        uint32_t GetHeight() const override { return m_Extent.height; }
        VkFramebuffer GetHandle() const { return m_Framebuffer; }
    private:
        VkDevice m_Device = VK_NULL_HANDLE;
        VkFramebuffer m_Framebuffer = VK_NULL_HANDLE;
        VkExtent2D m_Extent{}; 
    };
}