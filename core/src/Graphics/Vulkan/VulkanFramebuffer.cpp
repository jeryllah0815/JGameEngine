#include "pch.h"
#include "VulkanFramebuffer.h"
#include "VulkanContext.h"
namespace Core
{
    VulkanFramebuffer::VulkanFramebuffer(const FramebufferSpecification& spec)
    {
        m_Specification = spec;
        Invalidate();
    }

    VulkanFramebuffer::~VulkanFramebuffer()
    {
        CleanUp();
    }

    void VulkanFramebuffer::Invalidate()
    {
        CleanUp();

        m_RenderPass = VulkanContext::GetPipeline()->GetRenderPass();

        if (m_Specification.IsSwapChainTarget)
        {
            // Get the full vector of views from the swapchain
            auto& swapchainViews = VulkanContext::GetSwapchain()->GetImageViews();
            
            // Find out which specific index this framebuffer instance is allocated for
            int fbIndex = VulkanContext::GetFramebufferIndex(this);
            
            if (fbIndex != -1 && static_cast<size_t>(fbIndex) < swapchainViews.size())
            {
                m_Attachments.push_back(swapchainViews[fbIndex]); 
            }
            else
            {
                m_Attachments.push_back(swapchainViews[0]);
            }
        }
        else
        {
            // (Future offscreen texture creation logic)
        }

        VkFramebufferCreateInfo framebufferInfo{};
        framebufferInfo.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
        framebufferInfo.renderPass = m_RenderPass;
        framebufferInfo.attachmentCount = static_cast<uint32_t>(m_Attachments.size()); // 🟢 Evaluates to exactly 1!
        framebufferInfo.pAttachments = m_Attachments.data();
        framebufferInfo.width = m_Specification.Width;
        framebufferInfo.height = m_Specification.Height;
        framebufferInfo.layers = 1;

        if (vkCreateFramebuffer(VulkanContext::GetDevice()->GetLogicalDevice(), &framebufferInfo, nullptr, &m_Framebuffer) != VK_SUCCESS)
            ENGINE_CORE_ASSERT(false, "Failed to create framebuffer!");
    }

    void VulkanFramebuffer::CleanUp()
    {
        if (m_Framebuffer != VK_NULL_HANDLE)
        {
            vkDestroyFramebuffer(VulkanContext::GetDevice()->GetLogicalDevice(), m_Framebuffer, nullptr);
            m_Framebuffer = VK_NULL_HANDLE;
        }
        
        m_Attachments.clear();
    }
}