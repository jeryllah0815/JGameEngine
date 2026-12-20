#pragma once

#include <unordered_map>
#include <cstdint>
#include <volk.h>

#include "Core/UI/UIRenderer.h"

struct ImDrawData;

namespace Core
{
    struct VulkanImGuiRendererSpecification
    {
        VkInstance Instance = VK_NULL_HANDLE;
        VkPhysicalDevice PhysicalDevice = VK_NULL_HANDLE;
        VkDevice Device = VK_NULL_HANDLE;

        uint32_t QueueFamily = 0;
        VkQueue Queue = VK_NULL_HANDLE;

        VkRenderPass RenderPass = VK_NULL_HANDLE;
        VkFormat ColorFormat = VK_FORMAT_UNDEFINED;

        uint32_t MinImageCount = 0;
        uint32_t ImageCount = 0;
    };

    class VulkanImGuiRenderer : public UIRenderer
    {
    public:
        VulkanImGuiRenderer() = default;
        ~VulkanImGuiRenderer() override;

        void Init(const VulkanImGuiRendererSpecification& specification);
        void Shutdown();

        void NewFrame() override;
        void Render(ImDrawData* drawData, VkCommandBuffer commandBuffer);

        ImTextureID RegisterTexture(const Texture2D& texture) override;
        void UnregisterTexture(const Texture2D& texture) override;

        VulkanImGuiRenderer(const VulkanImGuiRenderer&) = delete;
        VulkanImGuiRenderer& operator=(const VulkanImGuiRenderer&) = delete;
        VulkanImGuiRenderer(VulkanImGuiRenderer&&) = delete;
        VulkanImGuiRenderer& operator=(VulkanImGuiRenderer&&) = delete;
    private:
        std::unordered_map<VkImageView, VkDescriptorSet> m_TextureDescriptors;
        
        VkFormat m_ViewportColorFormat = VK_FORMAT_UNDEFINED;
        bool m_Initialized = false;
    };
}