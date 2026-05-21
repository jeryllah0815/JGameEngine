#pragma once
#include "Graphics/Framebuffer.h"
#include <volk.h>

namespace Core
{
    class VulkanFramebuffer : public Framebuffer
    {
    public:
        VulkanFramebuffer(const FramebufferSpecification& spec);
        virtual ~VulkanFramebuffer();

        virtual void Bind() override { }
        virtual void Unbind() override { }
        virtual void Resize(uint32_t width, uint32_t height) override { }
        virtual void* GetNativeHandle() const override { return (void*)m_Framebuffer; }

    private:
        void Invalidate();
        void CleanUp();

    private:
        VkFramebuffer m_Framebuffer = VK_NULL_HANDLE;
        VkRenderPass m_RenderPass = VK_NULL_HANDLE; 
        std::vector<VkImageView> m_Attachments;
    };
}