#pragma once

#include <unordered_map>
#include <volk.h>

#include "Core/UI/UIRenderer.h"

struct ImDrawData;
struct ImGui_ImplVulkan_InitInfo;

namespace Core
{
    class VulkanImGuiRenderer : public UIRenderer
    {
    public:
        VulkanImGuiRenderer() = default;
        ~VulkanImGuiRenderer() override;

        void Init(const ImGui_ImplVulkan_InitInfo& initInfo);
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
        bool m_Initialized = false;
    };
}