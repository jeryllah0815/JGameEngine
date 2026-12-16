#pragma once
#include <vector>
#include <array>

#include <volk.h>

#include "Core/base.h"
#include "Graphics/GraphicsContext.h"
#include "Graphics/Texture2D.h"
#include "Graphics/RenderFrameData.h"
#include "VulkanValidator.h"
#include "VulkanDevice.h"
#include "VulkanSwapChain.h"
#include "VulkanPipeline.h"
#include "VulkanFramebuffer.h"
#include "VulkanFrameResource.h"
#include "VulkanImage.h"
#include "VulkanMesh.h"
#include "VulkanRenderTarget.h"

namespace Core
{
    class VulkanImGuiRenderer;
    
    class VulkanContext : public GraphicsContext
    {
    public:
        VulkanContext();
        ~VulkanContext() override;

        void Init(Window* window) override;
        void RenderFrame(const std::span<const DrawCommand> draws, const RenderFrameData& frameData) override;
        void WaitIdle() override;
        void Shutdown() override;
        void RequestResize() override { m_SwapchainNeedsRebuild = true; }
        void RequestSceneResize(uint32_t width, uint32_t height) override;
        void PrepareFrame() override;
        void InitUI() override;
        void ShutdownUI() override;
        

        Unique<Texture2D> CreateTexture2D(
            const ImageData& imageData,
            TextureColorSpace colorSpace = TextureColorSpace::SRGB) override;
        Unique<Mesh> CreateMesh(const MeshData& meshData) override;
        Unique<Material> CreateMaterial(
            const Texture2D& texture, 
            const Texture2D& normalTexture, 
            const MaterialProperties& properties = {}) override;
        
        virtual bool NeedsUIRebuild() override { return m_UIRendererNeedsRebuild; }
        const Texture2D& GetSceneColorTexture() const override;
        UIRenderer& GetUIRenderer() override;
        static VulkanDevice* GetDevice() { return s_ActiveContext ? &s_ActiveContext->m_VKDevice : nullptr; }
    private:
        void CreateInstance();
        void RecordCommandBuffer(
            uint32_t imageIndex, 
            VulkanFrameResource& frame, 
            std::span<const DrawCommand> draws,
            bool renderMainWindow);
        void RecordScenePass(
            VkCommandBuffer commandBuffer,
            const VulkanPipeline& pipeline,
            VkFramebuffer framebuffer,
            VkExtent2D extent,
            const VulkanFrameResource& frame,
            std::span<const DrawCommand> draws);
        void RecordUIPass(
            VkCommandBuffer commandBuffer,
            uint32_t imageIndex);
        void CreatePipeline();
        void CreateFramebuffers();
        bool RecreateSwapchain();
        void CreateDepthResources();
        void CreateColorResources();
        void CreateOffscreenResources();
        void CreateOffscreenTargets();
        void ApplyPendingSceneResize();
        VkExtent2D ClampSceneExtent(VkExtent2D extent) const;
        void RenderPlatformWindows();
        
    private:
        static constexpr uint32_t s_MaxFramesInFlight = 2;
        inline static VulkanContext* s_ActiveContext = nullptr;
    
        Window* m_Window = nullptr;

        VkInstance m_Instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
        VulkanValidator m_Validator;  
        VulkanDevice m_VKDevice;  
        VulkanSwapChain m_Swapchain;
        VulkanPipeline m_Pipeline;
        VulkanPipeline m_OffscreenPipeline;
        Unique<VulkanImGuiRenderer> m_ImGuiRenderer;

        std::vector<Unique<VulkanImage>> m_ColorImages;
        std::vector<Unique<VulkanImage>> m_DepthImages;
        std::vector<Unique<VulkanFramebuffer>> m_Framebuffers;

        std::array<Unique<VulkanRenderTarget>, s_MaxFramesInFlight> m_OffscreenTargets{};
        std::array<Unique<VulkanFrameResource>, s_MaxFramesInFlight> m_FrameResources{};
        
        VkFormat m_DepthFormat = VK_FORMAT_UNDEFINED;
        VkFormat m_UIViewportColorFormat = VK_FORMAT_UNDEFINED;
        VkSampleCountFlagBits m_MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        VkSampleCountFlagBits m_OffscreenSamples = VK_SAMPLE_COUNT_1_BIT;
        VkExtent2D m_MaxOffscreenExtent{};
        VkExtent2D m_OffscreenExtent{1280, 720};
        VkExtent2D m_PendingOffscreenExtent{};
        uint32_t m_CurrentFrame = 0;
        uint32_t m_UIMinImageCount = 0;
        bool m_SwapchainNeedsRebuild = false;
        bool m_UIRendererNeedsRebuild = false;
    };
}