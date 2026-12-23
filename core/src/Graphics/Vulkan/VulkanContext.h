#pragma once

#include <array>
#include <cstdint>
#include <span>
#include <vector>

#include <volk.h>

#include "Core/base.h"
#include "Graphics/GraphicsContext.h"
#include "Graphics/Texture2D.h"
#include "VulkanValidator.h"
#include "VulkanDevice.h"
#include "VulkanSwapchain.h"
#include "VulkanPipeline.h"
#include "VulkanFramebuffer.h"
#include "VulkanFrameResource.h"
#include "VulkanRenderTarget.h"
#include "VulkanSwapchainRenderPass.h"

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
        void RequestResize() override;
        void RequestSceneResize(uint32_t width, uint32_t height) override;
        void PrepareFrame() override;
        void InitUI() override;
        void ShutdownUI() override;

        Unique<Texture2D> CreateTexture2D(const ImageData& imageData,
                                          TextureColorSpace colorSpace = TextureColorSpace::SRGB) override;
        Unique<Mesh> CreateMesh(const MeshData& meshData) override;
        Unique<Material> CreateMaterial(const Texture2D& texture,
                                        const Texture2D& normalTexture,
                                        const MaterialProperties& properties = {}) override;

        bool NeedsUIRebuild() const override;
        const Texture2D& GetSceneColorTexture() const override;
        UIRenderer& GetUIRenderer() override;

    private:
        void CreateInstance();
        void RecordCommandBuffer(uint32_t imageIndex,
                                 VulkanFrameResource& frame,
                                 std::span<const DrawCommand> draws,
                                 bool renderMainWindow);
        void RecordScenePass(VkCommandBuffer commandBuffer,
                             const VulkanPipeline& pipeline,
                             VkFramebuffer framebuffer,
                             VkExtent2D extent,
                             const VulkanFrameResource& frame,
                             std::span<const DrawCommand> draws);
        void RecordUIPass(VkCommandBuffer commandBuffer, uint32_t imageIndex);
        void CreateFramebuffers();
        bool RecreateSwapchain();
        void CreateOffscreenResources();
        Unique<VulkanRenderTarget> CreateOffscreenTarget();
        void ApplyPendingSceneResize();
        VkExtent2D ClampSceneExtent(VkExtent2D extent) const;
        void RenderPlatformWindows();

    private:
        enum class SwapchainUpdate
        {
            None,
            Resize,
            Suboptimal,
            OutOfDate
        };
        static constexpr uint32_t s_MaxFramesInFlight = 2;
        static constexpr std::uint64_t s_ResizeIntervalMs = 50;

        Window* m_Window = nullptr;

        VkInstance m_Instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
        VulkanValidator m_Validator;
        VulkanDevice m_Device;
        VulkanSwapchain m_Swapchain;
        VulkanSwapchainRenderPass m_SwapchainRenderPass;
        VulkanPipeline m_OffscreenPipeline;
        Unique<VulkanImGuiRenderer> m_ImGuiRenderer;

        std::vector<Unique<VulkanFramebuffer>> m_Framebuffers;

        std::array<Unique<VulkanRenderTarget>, s_MaxFramesInFlight> m_OffscreenTargets{};
        std::array<Unique<VulkanFrameResource>, s_MaxFramesInFlight> m_FrameResources{};

        VulkanRenderTargetSpecification m_OffscreenSpecification{};

        VkExtent2D m_MaxOffscreenExtent{};
        VkExtent2D m_OffscreenExtent{1280, 720};
        VkExtent2D m_PendingOffscreenExtent{};

        uint32_t m_CurrentFrame = 0;
        uint32_t m_UIMinImageCount = 0;

        bool m_UIRendererNeedsRebuild = false;

        SwapchainUpdate m_SwapchainUpdate = SwapchainUpdate::None;

        std::uint64_t m_NextResizeMs = 0;
        std::uint64_t m_NextSceneResizeMs = 0;
    };
}
