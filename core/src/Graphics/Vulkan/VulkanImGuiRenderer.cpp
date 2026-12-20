#include "pch.h"
#include "VulkanImGuiRenderer.h"

#include <format>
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

    void VulkanImGuiRenderer::Init(const VulkanImGuiRendererSpecification& specification)
    {
        ENGINE_CORE_ASSERT(!m_Initialized, 
            "ImGui Vulkan renderer is already initialized!");

        ENGINE_CORE_ASSERT(ImGui::GetCurrentContext() != nullptr,
            "Create the ImGui context before its Vulkan renderer!");

        
        ENGINE_CORE_ASSERT(
            specification.Instance != VK_NULL_HANDLE &&
            specification.PhysicalDevice != VK_NULL_HANDLE &&
            specification.Device != VK_NULL_HANDLE &&
            specification.Queue != VK_NULL_HANDLE &&
            specification.RenderPass != VK_NULL_HANDLE,
            "ImGui renderer requires valid Vulkan resources!");

        ENGINE_CORE_ASSERT(
            specification.ColorFormat != VK_FORMAT_UNDEFINED,
            "ImGui renderer requires a valid color format!");

        ENGINE_CORE_ASSERT(
            specification.MinImageCount >= 2 &&
            specification.ImageCount >= specification.MinImageCount,
            "Invalid ImGui swapchain image count!");

        
        ImGui_ImplVulkan_InitInfo info{};
        info.ApiVersion = VK_API_VERSION_1_0;

        info.Instance = specification.Instance;
        info.PhysicalDevice = specification.PhysicalDevice;
        info.Device = specification.Device;

        info.QueueFamily = specification.QueueFamily;
        info.Queue = specification.Queue;

        info.DescriptorPoolSize = 128;
        info.MinImageCount = specification.MinImageCount;
        info.ImageCount = specification.ImageCount;

        info.PipelineInfoMain.RenderPass = specification.RenderPass;
        info.PipelineInfoMain.Subpass = 0;
        info.PipelineInfoMain.MSAASamples = VK_SAMPLE_COUNT_1_BIT;

        info.PipelineInfoForViewports.Subpass = 0;
        info.PipelineInfoForViewports.MSAASamples = VK_SAMPLE_COUNT_1_BIT;
        
        m_ViewportColorFormat = specification.ColorFormat;

        auto& viewportRenderingInfo = info.PipelineInfoForViewports.PipelineRenderingCreateInfo;
        viewportRenderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;

        viewportRenderingInfo.colorAttachmentCount = 1;
        viewportRenderingInfo.pColorAttachmentFormats = &m_ViewportColorFormat;

        info.CheckVkResultFn = [](VkResult result)
        {
            ENGINE_CORE_ASSERT(
                result >= VK_SUCCESS,
                std::format(
                    "ImGui Vulkan operation failed: {}",
                    static_cast<int>(result)));
        };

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