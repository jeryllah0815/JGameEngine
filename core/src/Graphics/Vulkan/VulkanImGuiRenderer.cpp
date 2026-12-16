#include "pch.h"
#include "VulkanImGuiRenderer.h"

#include <imgui.h>
#include <imgui_impl_vulkan.h>

#include "Core/base.h"

namespace Core
{
    VulkanImGuiRenderer::~VulkanImGuiRenderer()
    {
        Shutdown();
    }

    void VulkanImGuiRenderer::Init(const ImGui_ImplVulkan_InitInfo& initInfo)
    {
        ENGINE_CORE_ASSERT(!m_Initialized, 
            "ImGui Vulkan renderer is already initialized!");

        ENGINE_CORE_ASSERT(ImGui::GetCurrentContext() != nullptr,
            "Create the ImGui context before its Vulkan renderer!");

        auto info = initInfo;

        const bool functionsLoaded = ImGui_ImplVulkan_LoadFunctions(
            info.ApiVersion,
            [](const char* name, void* userData) -> PFN_vkVoidFunction
            {
                const VkInstance instance = *static_cast<const VkInstance*>(userData);
                return vkGetInstanceProcAddr(instance, name);
            },
            &info.Instance);
        
        ENGINE_CORE_ASSERT(functionsLoaded, 
            "Failed to load ImGui Vulkan Functions!");

        const bool initialized = ImGui_ImplVulkan_Init(&info);
        ENGINE_CORE_ASSERT(initialized,
            "Failed to initialize ImGui Vulkan Renderer!");

        m_Initialized = initialized;
    }
    
    void VulkanImGuiRenderer::Shutdown()
    {
        if (!m_Initialized)
            return;

        ImGui_ImplVulkan_Shutdown();

        m_Initialized = false;
    }

    void VulkanImGuiRenderer::NewFrame()
    {
        ENGINE_CORE_ASSERT(m_Initialized,
            "ImGui Vulkan renderer is not initialized!");

        ImGui_ImplVulkan_NewFrame();
    }
    
    void VulkanImGuiRenderer::Render(ImDrawData* drawData, VkCommandBuffer commandBuffer)
    {
        ENGINE_CORE_ASSERT(m_Initialized,
            "ImGui Vulkan renderer is not initialized!");

        ENGINE_CORE_ASSERT(drawData != nullptr,
            "ImGui draw data is missing!");

        ENGINE_CORE_ASSERT(commandBuffer != VK_NULL_HANDLE,
            "ImGui rendering requires a command buffer!");

        ImGui_ImplVulkan_RenderDrawData(
            drawData,
            commandBuffer);
    }
}