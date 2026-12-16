#include "pch.h"
#include "VulkanImGuiRenderer.h"

#include <imgui.h>
#include <imgui_impl_vulkan.h>

#include "Core/base.h"
#include "VulkanTexture2D.h"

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

        m_TextureDescriptors.clear();
        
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

    ImTextureID VulkanImGuiRenderer::RegisterTexture(
    const Texture2D& texture)
    {
        ENGINE_CORE_ASSERT(m_Initialized,
            "ImGui Vulkan renderer is not initialized!");

        const auto* vulkanTexture = dynamic_cast<const VulkanTexture2D*>(&texture);

        ENGINE_CORE_ASSERT(vulkanTexture != nullptr,
            "Vulkan UI Renderer requires a Vulkan Texture!");

        const VkImageView view = vulkanTexture->GetImageView();

        const auto found = m_TextureDescriptors.find(view);

        if (found != m_TextureDescriptors.end())
            return (ImTextureID)found->second;

        const VkDescriptorSet descriptor = ImGui_ImplVulkan_AddTexture(
            view,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        
        ENGINE_CORE_ASSERT(descriptor != VK_NULL_HANDLE,
            "Failed to register ImGui Texture!");

        m_TextureDescriptors.emplace(view, descriptor);

        return (ImTextureID)descriptor;
    }

    void VulkanImGuiRenderer::UnregisterTexture(
    const Texture2D& texture)
    {
        ENGINE_CORE_ASSERT(m_Initialized,
            "ImGui Vulkan renderer is not initialized!");
        
        const auto* vulkanTexture =
        dynamic_cast<const VulkanTexture2D*>(&texture);

        ENGINE_CORE_ASSERT(vulkanTexture != nullptr,
            "Vulkan UI renderer requires a Vulkan texture!");
        
        const auto found = m_TextureDescriptors.find(vulkanTexture->GetImageView());

        if (found == m_TextureDescriptors.end())
            return;

        ImGui_ImplVulkan_RemoveTexture(found->second);

        m_TextureDescriptors.erase(found);
    }
}