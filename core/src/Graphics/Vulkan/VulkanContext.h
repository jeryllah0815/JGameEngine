#pragma once
#include <vector>
#include <chrono>
#include <array>
#include <span>

#include <volk.h>

#include "Core/base.h"
#include "Graphics/GraphicsContext.h"
#include "Graphics/Texture2D.h"
#include "VulkanValidator.h"
#include "VulkanDevice.h"
#include "VulkanSwapChain.h"
#include "VulkanPipeline.h"
#include "VulkanFramebuffer.h"
#include "VulkanFrameResource.h"
#include "VulkanBuffer.h"
#include "VulkanImage.h"
#include "Graphics/Vertex.h"

namespace Core
{
    class VulkanContext : public GraphicsContext
    {
    public:
        VulkanContext();
        ~VulkanContext() override;

        void Init(Window* window) override;
        void SwapBuffers() override;
        void Shutdown() override;
        
        void RequestResize() override { m_SwapchainNeedsRebuild = true; }
        Unique<Texture2D> CreateTexture2D(const ImageData& imageData) override;

        static VulkanDevice* GetDevice() { return s_ActiveContext ? &s_ActiveContext->m_VKDevice : nullptr; }
        static VulkanSwapChain* GetSwapchain() { return s_ActiveContext ? &s_ActiveContext->m_Swapchain : nullptr; }
        static VulkanPipeline* GetPipeline() { return s_ActiveContext ? &s_ActiveContext->m_Pipeline : nullptr; }
    private:
        void CreateInstance();
        void RecordCommandBuffer(uint32_t imageIndex, VulkanFrameResource& frame);
        void CreatePipeline();
        void CreateFramebuffers();
        bool RecreateSwapchain();
        void CreateVertexBuffer(std::span<const Vertex> vertices);
        void CreateIndexBuffer(std::span<const uint16_t> indices);
        void CreateDepthResources();
    private:
        static constexpr uint32_t s_MaxFramesInFlight = 2;
        inline static VulkanContext* s_ActiveContext = nullptr;

        Window* m_Window = nullptr;

        VkInstance m_Instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;

        VulkanValidator m_Validator;  
        VulkanDevice m_VKDevice;  
        
        Unique<VulkanBuffer> m_VertexBuffer;
        Unique<VulkanBuffer> m_IndexBuffer;
        uint32_t m_IndexCount = 0;
        
        VulkanSwapChain m_Swapchain;
        bool m_SwapchainNeedsRebuild = false;

        VulkanPipeline m_Pipeline;
        
        VkFormat m_DepthFormat = VK_FORMAT_UNDEFINED;
        std::vector<Unique<VulkanFramebuffer>> m_Framebuffers;
        std::vector<Unique<VulkanImage>> m_DepthImages;

        std::array<Unique<VulkanFrameResource>, s_MaxFramesInFlight> m_FrameResources{};
        uint32_t m_CurrentFrame = 0;

        std::chrono::steady_clock::time_point m_AnimationStartTime{};
        Unique<Texture2D> m_TestTexture;
    };
}