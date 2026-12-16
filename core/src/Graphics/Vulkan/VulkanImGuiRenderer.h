#pragma once

#include <volk.h>

struct ImDrawData;
struct ImGui_ImplVulkan_InitInfo;

namespace Core
{
    class VulkanImGuiRenderer
    {
    public:
        VulkanImGuiRenderer() = default;
        ~VulkanImGuiRenderer();

        void Init(const ImGui_ImplVulkan_InitInfo& initInfo);
        void Shutdown();

        void NewFrame();
        void Render(ImDrawData* drawData, VkCommandBuffer commandBuffer);

        VulkanImGuiRenderer(const VulkanImGuiRenderer&) = delete;
        VulkanImGuiRenderer& operator=(const VulkanImGuiRenderer&) = delete;
        VulkanImGuiRenderer(VulkanImGuiRenderer&&) = delete;
        VulkanImGuiRenderer& operator=(VulkanImGuiRenderer&&) = delete;
    private:
        bool m_Initialized = false;
    };
}