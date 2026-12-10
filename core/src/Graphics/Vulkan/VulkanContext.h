#pragma once
#include <volk.h>
#include <vector>
#include <chrono>
#include "Core/base.h"
#include "Graphics/GraphicsContext.h"
#include "VulkanValidator.h"
#include "VulkanDevice.h"
#include "VulkanSwapChain.h"
#include "VulkanPipeline.h"
#include "VulkanFramebuffer.h"
#include "VulkanFrameResource.h"
#include "VulkanBuffer.h"

namespace Core
{
    class VulkanContext : public GraphicsContext
    {
    public:
        VulkanContext();
        virtual ~VulkanContext() override;

        virtual void Init(Window* window) override;
        virtual void SwapBuffers() override;
        virtual void Shutdown() override;
        
        virtual void RequestResize() override { m_SwapchainNeedsRebuild = true; }

        static VulkanDevice* GetDevice() { return s_ActiveContext ? &s_ActiveContext->m_VKDevice : nullptr; }
        static VulkanSwapChain* GetSwapchain() { return s_ActiveContext ? &s_ActiveContext->m_Swapchain : nullptr; }
        static VulkanPipeline* GetPipeline() { return s_ActiveContext ? &s_ActiveContext->m_Pipeline : nullptr; }
    private:
        void CreateInstance();
        void RecordCommandBuffer(uint32_t imageIndex, VulkanFrameResource& frame);
        void CreatePipeline();
        void CreateFramebuffers();
        bool RecreateSwapchain();
        void CreateVertexBuffer();
        void CreateIndexBuffer();
    private:
        VkInstance m_Instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
        VulkanValidator m_Validator;  
        VulkanDevice m_VKDevice;  
        VulkanSwapChain m_Swapchain;
        VulkanPipeline m_Pipeline;

        std::vector<Unique<VulkanFramebuffer>> m_Framebuffers;
        Unique<VulkanFrameResource> m_FrameResource;
        Unique<VulkanBuffer> m_VertexBuffer;
        Unique<VulkanBuffer> m_IndexBuffer;
        uint32_t m_IndexCount = 0;

        Window* m_Window = nullptr;
        bool m_SwapchainNeedsRebuild = false;

        std::chrono::steady_clock::time_point m_AnimationStartTime{};

        inline static VulkanContext* s_ActiveContext = nullptr;
    };
}