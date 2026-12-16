#include "pch.h"
#include "VulkanContext.h"

#include <array>
#include <format>
#include <algorithm>
#include <SDL3/SDL_vulkan.h>
#include <imgui.h>
#include <imgui_impl_vulkan.h>

#include "VulkanImage.h"
#include "VulkanTexture2D.h"
#include "VulkanMaterial.h"
#include "VulkanImGuiRenderer.h"

namespace Core
{   
    VulkanContext::VulkanContext() 
    {
        ENGINE_CORE_ASSERT(s_ActiveContext == nullptr, "VulkanContext already exists!");
        s_ActiveContext = this;
    }

    VulkanContext::~VulkanContext()
    {
        Shutdown();
        if (s_ActiveContext == this)
            s_ActiveContext = nullptr;
    }

    void VulkanContext::Init(Window* window)
    {
        m_Window = window;
        if(volkInitialize() != VK_SUCCESS)
            ENGINE_CORE_ASSERT(false, "Failed to initialize Volk!");

        CreateInstance();
        volkLoadInstance(m_Instance);
        m_Validator.InitializeDebugMessenger(m_Instance);

        if (!SDL_Vulkan_CreateSurface(window->GetSDLWindow(), m_Instance, nullptr, &m_Surface))        
            ENGINE_CORE_ASSERT(false, std::format("Failed to create cross-platform Vulkan Surface: {0}", SDL_GetError()));
        
        ENGINE_LOG_INFO("Vulkan instance created successfully!");

        m_VKDevice.Init(m_Instance, m_Surface);

        m_DepthFormat = m_VKDevice.FindDepthFormat();
        const auto queueFamilies = m_VKDevice.FindQueueFamilies(m_VKDevice.GetPhysicalDevice());

        m_Swapchain.Init(window, m_VKDevice, m_Surface);

        m_MSAASamples = m_VKDevice.FindSupportedSampleCount(m_Swapchain.GetFormat(), m_DepthFormat);
        ENGINE_LOG_INFO("Selected MSAA target: {}x", static_cast<uint32_t>(m_MSAASamples));

        CreatePipeline();
        CreateColorResources();
        CreateDepthResources();
        CreateFramebuffers();

        for (auto& frame : m_FrameResources)
        {
            frame = CreateUnique<VulkanFrameResource>(
                m_VKDevice.GetLogicalDevice(), 
                m_VKDevice.GetPhysicalDevice(), 
                queueFamilies.graphicsFamily.value(),
                m_Pipeline.GetCameraDescriptorSetLayout());
        }
        m_CurrentFrame = 0;

        CreateOffscreenResources();
    }

    void VulkanContext::RenderFrame(const std::span<const DrawCommand> draws, const RenderFrameData& frameData)
    {
        SDL_Window* window = m_Window->GetSDLWindow();

        int width = 0;
        int height = 0;

        const bool gotSize = SDL_GetWindowSizeInPixels(window, &width, &height);

        ENGINE_CORE_ASSERT(
            gotSize,
            "Failed to query window pixel size!");
            
        bool renderMainWindow =
            !(SDL_GetWindowFlags(window) &
            (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)) &&
            width > 0 && height > 0;

        if (!renderMainWindow)
            m_SwapchainNeedsRebuild = true;
        else if (m_SwapchainNeedsRebuild && !RecreateSwapchain())
            renderMainWindow = false;
        
        if (m_UIRendererNeedsRebuild)
            return;   
        
        auto& frame = *m_FrameResources[m_CurrentFrame];
        frame.WaitUntilAvailable();

        const VkSemaphore imageAvailable = frame.GetImageAvailableSemaphore();

        uint32_t imageIndex = 0;
        bool isSuboptimal = false;
        VkResult res = VK_SUCCESS;

        if (renderMainWindow)
        {
            res = m_Swapchain.AcquireNextImage(
                imageAvailable,
                imageIndex);

            if (res == VK_ERROR_OUT_OF_DATE_KHR)
            {
                m_SwapchainNeedsRebuild = true;
                renderMainWindow = false;
            }
            else
            {
                ENGINE_CORE_ASSERT(
                    res == VK_SUCCESS ||
                    res == VK_SUBOPTIMAL_KHR,
                    "Failed to acquire swapchain image!");

                isSuboptimal = res == VK_SUBOPTIMAL_KHR;
            }
        }

        UniformBufferObject uniforms{};
        uniforms.View = frameData.View;
        uniforms.Projection = frameData.Projection;
        uniforms.Projection[1][1] *= -1.0f;
        uniforms.LightDirectionAmbient = Math::Vec4{
            frameData.LightDirection,
            frameData.AmbientStrength,
        };
        uniforms.LightIntensity = Math::Vec4{
            frameData.LightColor,
            frameData.LightIntensity
        };
        uniforms.CameraPosition = Math::Vec4{
            frameData.CameraPosition,
            1.0f  
        };
        frame.UpdateUniformBuffer(uniforms);
        
        RecordCommandBuffer(imageIndex, frame, draws, renderMainWindow);

        const VkCommandBuffer commandbuffer = frame.GetCommandBuffer();
        const VkSemaphore renderFinished = renderMainWindow 
            ? m_Swapchain.GetRenderFinishedSemaphore(imageIndex) 
            : VK_NULL_HANDLE;

        const VkPipelineStageFlags waitStage =
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = renderMainWindow ? 1u : 0u;
        submitInfo.pWaitSemaphores = renderMainWindow ? &imageAvailable : nullptr;
        submitInfo.pWaitDstStageMask = renderMainWindow ? &waitStage : nullptr;
        submitInfo.signalSemaphoreCount = renderMainWindow ? 1u : 0u;
        submitInfo.pSignalSemaphores = renderMainWindow ? &renderFinished : nullptr;

        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandbuffer;

        frame.ResetFence();
        res = vkQueueSubmit(m_VKDevice.GetGraphicsQueue(), 1, &submitInfo, frame.GetFrameFence());
        
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to submit graphics commands!");

        if (renderMainWindow)
        {
            res = m_Swapchain.Present(m_VKDevice.GetPresentQueue(), imageIndex);
            if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR)
                m_SwapchainNeedsRebuild = true;
            else
               ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to present swapchain image!");
    
            if (isSuboptimal)
                m_SwapchainNeedsRebuild = true;
    
            if (m_SwapchainNeedsRebuild)
                ENGINE_LOG_TRACE("Main swapchain rebuild scheduled.");
        }

        RenderPlatformWindows();
        m_CurrentFrame = (m_CurrentFrame + 1) % s_MaxFramesInFlight;
    }

    void VulkanContext::WaitIdle()
    {
        const VkDevice device = m_VKDevice.GetLogicalDevice();
        if (device == VK_NULL_HANDLE) 
            return;

        const VkResult result = vkDeviceWaitIdle(device);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to wait for device idle!");
    }
    
    void VulkanContext::Shutdown()
    {
        if (m_Instance == VK_NULL_HANDLE) return;

        ENGINE_LOG_INFO("Shutting down Vulkan context...");
        
        WaitIdle();

        m_ImGuiRenderer.reset();

        for (auto& frame : m_FrameResources)
            frame.reset();
        m_CurrentFrame = 0;      
        
        for (auto& target : m_OffscreenTargets)
            target.reset();

        m_OffscreenPipeline.Shutdown();
        
        m_Framebuffers.clear();
        m_DepthImages.clear();
        m_ColorImages.clear();

        m_Pipeline.Shutdown();
        m_Swapchain.Shutdown();
        m_VKDevice.Shutdown();

        vkDestroySurfaceKHR(m_Instance, m_Surface, nullptr);
        m_Surface = VK_NULL_HANDLE;

        m_Validator.ShutdownDebugMessenger(m_Instance);

        vkDestroyInstance(m_Instance, nullptr);
        m_Instance = VK_NULL_HANDLE;
    }

    void VulkanContext::RequestSceneResize(uint32_t width, uint32_t height)
    {
        if (width == 0 || height == 0)
            return;

        m_PendingOffscreenExtent = ClampSceneExtent({width, height});
    }

    void VulkanContext::ApplyPendingSceneResize()
    {
        const VkExtent2D extent = m_PendingOffscreenExtent;
        m_PendingOffscreenExtent = {};
        
        if (extent.width == 0 || extent.height == 0)
            return;

        if (extent.width == m_OffscreenExtent.width && extent.height == m_OffscreenExtent.height)
            return;
        
        WaitIdle();

        for (auto& frame : m_FrameResources)
        {
            const VkResult result = vkResetCommandBuffer(
                frame->GetCommandBuffer(),
                0);

            ENGINE_CORE_ASSERT(result == VK_SUCCESS,
                "Failed to reset command buffer before scene resize!");
        }

        for (auto& target : m_OffscreenTargets)
        {
            if (target && m_ImGuiRenderer)
            {
                m_ImGuiRenderer->UnregisterTexture(target->GetColorTexture());
            }
            target.reset();
        }
        m_OffscreenExtent = extent;

        CreateOffscreenTargets();
    }

    VkExtent2D VulkanContext::ClampSceneExtent(VkExtent2D extent) const
    {  
        if (extent.width == 0 || extent.height == 0)
            return {};

        ENGINE_CORE_ASSERT(
            m_MaxOffscreenExtent.width > 0 &&
            m_MaxOffscreenExtent.height > 0,
            "Scene extent limits are not initialized!");
            
        const double scale = std::min({
            1.0,
            static_cast<double>(m_MaxOffscreenExtent.width) / extent.width,
            static_cast<double>(m_MaxOffscreenExtent.height) / extent.height
        });

        return {
            std::clamp(
                static_cast<uint32_t>(std::floor(extent.width * scale)),
                1u,
                m_MaxOffscreenExtent.width
            ),
            std::clamp(
                static_cast<uint32_t>(std::floor(extent.height * scale)),
                1u,
                m_MaxOffscreenExtent.height
            )
        };
    }
    
    void VulkanContext::RenderPlatformWindows()
    {
        if (!(ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable))
            return;

        ImGui::UpdatePlatformWindows();

        if (ImGui::GetPlatformIO().Viewports.Size <= 1)
            return;

        ImGui::RenderPlatformWindowsDefault();

        WaitIdle();
    }

    void VulkanContext::InitUI()
    {
        ENGINE_CORE_ASSERT(
            m_ImGuiRenderer == nullptr,
            "Vulkan UI renderer is already initialized!");

        const auto queueFamilies = m_VKDevice.FindQueueFamilies(m_VKDevice.GetPhysicalDevice());

        VkBool32 presentationSupported = VK_FALSE;

        const VkResult presentationResult = vkGetPhysicalDeviceSurfaceSupportKHR(
            m_VKDevice.GetPhysicalDevice(),
            queueFamilies.graphicsFamily.value(),
            m_Surface,
            &presentationSupported);

        ENGINE_CORE_ASSERT(
            presentationResult == VK_SUCCESS &&
            presentationSupported == VK_TRUE,
            "ImGui platform windows require a graphics queue with presentation support!"); 

        const auto swapchainSupport = VulkanSwapChain::QuerySwapChainSupport(m_VKDevice.GetPhysicalDevice(), m_Surface);

        const uint32_t minImageCount = std::max(2u, swapchainSupport.capabilities.minImageCount);
        const uint32_t imageCount = static_cast<uint32_t>(m_Swapchain.GetImageViews().size());

        ENGINE_CORE_ASSERT(imageCount >= minImageCount,
            "Swapchain has too few images for ImGui!");

        ImGui_ImplVulkan_InitInfo info{};
        info.ApiVersion = VK_API_VERSION_1_0;

        info.Instance = m_Instance;
        info.PhysicalDevice = m_VKDevice.GetPhysicalDevice();
        info.Device = m_VKDevice.GetLogicalDevice();

        info.QueueFamily = queueFamilies.graphicsFamily.value();
        info.Queue = m_VKDevice.GetGraphicsQueue();

        info.DescriptorPoolSize = 128;
        info.MinImageCount = minImageCount;
        info.ImageCount = imageCount;

        info.PipelineInfoMain.RenderPass = m_Pipeline.GetRenderPass();
        info.PipelineInfoMain.Subpass = 0;
        info.PipelineInfoMain.MSAASamples = m_MSAASamples;

        info.PipelineInfoForViewports.Subpass = 0;
        info.PipelineInfoForViewports.MSAASamples = VK_SAMPLE_COUNT_1_BIT;

        m_UIViewportColorFormat = m_Swapchain.GetFormat();
        auto& viewportRenderingInfo = info.PipelineInfoForViewports.PipelineRenderingCreateInfo;
        viewportRenderingInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO;
        viewportRenderingInfo.colorAttachmentCount = 1;
        viewportRenderingInfo.pColorAttachmentFormats = &m_UIViewportColorFormat;

        info.CheckVkResultFn = [](VkResult result)
        {
            ENGINE_CORE_ASSERT(result >= VK_SUCCESS,
                std::format("ImGui Vulkan Operation failed: {}",
                static_cast<int>(result)));
        };

        m_ImGuiRenderer = CreateUnique<VulkanImGuiRenderer>();
        m_ImGuiRenderer->Init(info);
        m_UIMinImageCount = minImageCount;
        m_UIRendererNeedsRebuild = false;
    }

    void VulkanContext::PrepareFrame()
    {
        ApplyPendingSceneResize();
    }

    void VulkanContext::ShutdownUI()
    {
        if (!m_ImGuiRenderer)
            return;

        WaitIdle();
        m_ImGuiRenderer.reset();
    }

    void VulkanContext::CreateInstance()
    {
        VkApplicationInfo appInfo{};
        appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        appInfo.pApplicationName = "J Game Engine";
        appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.pEngineName = "J Game Engine";
        appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        appInfo.apiVersion = VK_API_VERSION_1_0;

        uint32_t sdlExtensionCount = 0;
        const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&sdlExtensionCount);
        if (!sdlExtensions) 
        {
            ENGINE_CORE_ASSERT(false, std::format("Failed to get Vulkan extensions from SDL: {0}", SDL_GetError()));
        }
        
        std::vector<const char*> instanceExts(sdlExtensions, sdlExtensions + sdlExtensionCount);
        std::vector<const char*> instanceLayers;

        m_Validator.PopulateExtsAndLayers(instanceExts, instanceLayers);

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(instanceExts.size());
        createInfo.ppEnabledExtensionNames = instanceExts.data();
        createInfo.enabledLayerCount = static_cast<uint32_t>(instanceLayers.size());
        createInfo.ppEnabledLayerNames = instanceLayers.data();

        VkDebugUtilsMessengerCreateInfoEXT debugCreateInfo{};
        m_Validator.PopulateDebugMessengerCreateInfo(debugCreateInfo, createInfo);
        
        VkResult result = vkCreateInstance(&createInfo, nullptr, &m_Instance);
        if (result != VK_SUCCESS) 
        {
            ENGINE_CORE_ASSERT(false, std::format("Failed to create Vulkan instance: {0}", static_cast<int>(result)));
        }
    }

    Unique<Texture2D> VulkanContext::CreateTexture2D(const ImageData& imageData, TextureColorSpace colorSpace)
    {
        return VulkanTexture2D::Create(m_VKDevice, imageData, colorSpace);
    }

    Unique<Mesh> VulkanContext::CreateMesh(const MeshData& meshData)
    {
        return CreateUnique<VulkanMesh>(m_VKDevice, meshData);
    }
    
    Unique<Material> VulkanContext::CreateMaterial(const Texture2D& texture, const Texture2D& normalTexture, const MaterialProperties& properties)
    {
        const auto* vulkanTexture = dynamic_cast<const VulkanTexture2D*>(&texture);
        const auto* vulkanNormalTexture = dynamic_cast<const VulkanTexture2D*>(&normalTexture);
        ENGINE_CORE_ASSERT(
            vulkanTexture != nullptr &&
            vulkanNormalTexture != nullptr, 
            "Vulkan material requires a VulkanTexture2D!");

        return CreateUnique<VulkanMaterial>(
            m_VKDevice.GetLogicalDevice(),
            m_Pipeline.GetTextureDescriptorSetLayout(),
            vulkanTexture->GetImageView(),
            vulkanTexture->GetSampler(),
            vulkanNormalTexture->GetImageView(),
            vulkanNormalTexture->GetSampler(),
            properties);
    }

    const Texture2D& VulkanContext::GetSceneColorTexture() const
    {
        const auto& target = m_OffscreenTargets[m_CurrentFrame];
        ENGINE_CORE_ASSERT(target != nullptr, "Scene color texture requires an initialized render target!");

        return target->GetColorTexture();
    }

    UIRenderer& VulkanContext::GetUIRenderer()
    {
        ENGINE_CORE_ASSERT(m_ImGuiRenderer != nullptr,
            "Vulkan UI renderer is not initialized!");

        return *m_ImGuiRenderer;
    }

    void VulkanContext::RecordCommandBuffer(uint32_t imageIndex, VulkanFrameResource& frame, std::span<const DrawCommand> draws, bool renderMainWindow)
    {
        ENGINE_CORE_ASSERT(imageIndex < m_Framebuffers.size(), "Invalid swapchain image index!");
        const VkCommandBuffer commandBuffer = frame.GetCommandBuffer();

        VkResult res = vkResetCommandBuffer(commandBuffer, 0);
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to reset Command Buffer!");

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
        
        res = vkBeginCommandBuffer(commandBuffer, &beginInfo);
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to begin Command Buffer!");
       
        ENGINE_CORE_ASSERT(m_OffscreenTargets[m_CurrentFrame] != nullptr, "Offscreen target is not initialized!");
        const auto& target = *m_OffscreenTargets[m_CurrentFrame];

        RecordScenePass(
            commandBuffer,
            m_OffscreenPipeline,
            target.GetFrameBuffer(),
            m_OffscreenExtent,
            frame,
            draws);

        if(renderMainWindow)
            RecordUIPass(commandBuffer, imageIndex);
        
        res = vkEndCommandBuffer(commandBuffer);
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to end command buffer!");
    }

    void VulkanContext::RecordScenePass(
        VkCommandBuffer commandBuffer,
        const VulkanPipeline& pipeline,
        VkFramebuffer framebuffer,
        VkExtent2D extent,
        const VulkanFrameResource& frame,
        std::span<const DrawCommand> draws)
    {
        std::array<VkClearValue, 2> clearValues{};
        clearValues[0].color = {{0.0f, 0.0f, 0.0f, 1.0f}};
        clearValues[1].depthStencil = {1.0f, 0};

        VkRenderPassBeginInfo passInfo{};
        passInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        passInfo.renderPass = pipeline.GetRenderPass();
        passInfo.framebuffer = framebuffer;
        passInfo.renderArea.offset = {0, 0};
        passInfo.renderArea.extent = extent;
        passInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        passInfo.pClearValues = clearValues.data();

        vkCmdBeginRenderPass(commandBuffer, &passInfo, VK_SUBPASS_CONTENTS_INLINE);

        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.GetHandle());
        
        const VkDescriptorSet cameraSet = frame.GetDescriptorSet();

        vkCmdBindDescriptorSets(
            commandBuffer, 
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            pipeline.GetPipelineLayout(),
            0,
            1, 
            &cameraSet,
            0,
            nullptr);

        VkViewport viewport{};
        viewport.x = 0.0f;
        viewport.y = 0.0f;
        viewport.width = static_cast<float>(extent.width);
        viewport.height = static_cast<float>(extent.height);
        viewport.minDepth = 0.0f;
        viewport.maxDepth = 1.0f;

        vkCmdSetViewport(commandBuffer, 0, 1, &viewport);
        
        VkRect2D scissor{};
        scissor.offset = {0, 0};
        scissor.extent = extent;

        vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

        for (const DrawCommand& draw : draws)
        {
            ENGINE_CORE_ASSERT(draw.Geometry != nullptr, "Draw commands requires geometry!");
            
            const auto* mesh = dynamic_cast<const VulkanMesh*>(draw.Geometry);
            ENGINE_CORE_ASSERT(mesh != nullptr, "VulkanContext requires a VulkanMesh!");

            mesh->Bind(commandBuffer);
    
            const auto* material = dynamic_cast<const VulkanMaterial*>(draw.Surface);
            ENGINE_CORE_ASSERT(material != nullptr, "Draw command requires a VulkanMaterial!");

            const VkDescriptorSet materialSet = material->GetDescriptorSet();
            vkCmdBindDescriptorSets(
                commandBuffer,
                VK_PIPELINE_BIND_POINT_GRAPHICS,
                pipeline.GetPipelineLayout(),
                1,
                1,
                &materialSet,
                0,
                nullptr
            );
            vkCmdPushConstants(
                commandBuffer,
                pipeline.GetPipelineLayout(),
                VK_SHADER_STAGE_VERTEX_BIT,
                0,
                static_cast<uint32_t>(sizeof(Math::Mat4)),
                &draw.Model
            );

            const MaterialProperties& properties = material->GetProperties();
            const Math::Vec4 surfaceParameters {
                properties.SpecularStrength,
                properties.Shininess,
                properties.NormalStrength,
                0.0f
            };
            vkCmdPushConstants(
                commandBuffer,
                pipeline.GetPipelineLayout(),
                VK_SHADER_STAGE_FRAGMENT_BIT,
                static_cast<uint32_t>(sizeof(Math::Mat4)),
                static_cast<uint32_t>(sizeof(surfaceParameters)),
                &surfaceParameters
            );

            vkCmdDrawIndexed(
                commandBuffer, 
                mesh->GetIndexCount(), 
                1, 
                0, 
                0, 
                0);
        }

        vkCmdEndRenderPass(commandBuffer);
    }

    void VulkanContext::RecordUIPass(
        VkCommandBuffer commandBuffer,
        uint32_t imageIndex)
    {
        ENGINE_CORE_ASSERT(m_ImGuiRenderer != nullptr,
            "Vulkan UI renderer is not initialized!");
            
        std::array<VkClearValue, 2> clearValues{};
        
        clearValues[0].color = {{0.0f, 0.0f, 0.0f, 1.0f}};
        clearValues[1].depthStencil = {1.0f, 0};

        VkRenderPassBeginInfo passInfo{};
        passInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        passInfo.renderPass = m_Pipeline.GetRenderPass();
        passInfo.framebuffer = m_Framebuffers[imageIndex]->GetHandle();
        passInfo.renderArea.offset = {0, 0};
        passInfo.renderArea.extent = m_Swapchain.GetExtent();
        passInfo.clearValueCount =
            static_cast<uint32_t>(clearValues.size());
        passInfo.pClearValues = clearValues.data();

        vkCmdBeginRenderPass(
            commandBuffer,
            &passInfo,
            VK_SUBPASS_CONTENTS_INLINE);

        m_ImGuiRenderer->Render(
            ImGui::GetDrawData(),
            commandBuffer);

        vkCmdEndRenderPass(commandBuffer);
    }
    void VulkanContext::CreatePipeline()
    {
        const VkDevice device = m_VKDevice.GetLogicalDevice(); 
        auto shader = CreateShared<VulkanShader>(device, "assets/shaders/Light.glsl");
        m_Pipeline.Init(
            device, 
            m_Swapchain.GetFormat(), 
            m_DepthFormat, 
            m_MSAASamples,
            *shader);
    }

    void VulkanContext::CreateFramebuffers()
    {
        ENGINE_CORE_ASSERT(m_Framebuffers.empty(), "Destroy old framebuffers before creating new ones");
        
        const auto& views = m_Swapchain.GetImageViews();
        const bool multisampled = m_MSAASamples != VK_SAMPLE_COUNT_1_BIT;

        ENGINE_CORE_ASSERT(
            views.size() == m_DepthImages.size(),
            "Depth attachment count mismatch!");

        ENGINE_CORE_ASSERT(
            !multisampled || views.size() == m_ColorImages.size(),
            "Color attachment count mismatch!");

        m_Framebuffers.reserve(views.size());

        for (size_t i = 0; i < views.size(); i++)
        {
            const std::array<VkImageView, 3> attachments = {
                multisampled ? m_ColorImages[i]->GetView() : views[i],
                m_DepthImages[i]->GetView(),
                multisampled ? views[i] : VK_NULL_HANDLE
            };
            
            const std::span<const VkImageView> usedAttachments{
                attachments.data(),
                multisampled ? 3u : 2u
            };

            m_Framebuffers.push_back(CreateUnique<VulkanFramebuffer>(
                m_VKDevice.GetLogicalDevice(),
                m_Pipeline.GetRenderPass(),
                usedAttachments,
                m_Swapchain.GetExtent()
            ));

        }
        
    }   

    bool VulkanContext::RecreateSwapchain()
    {
        SDL_Window* window = m_Window->GetSDLWindow();

        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
            return false;

        int width = 0;
        int height = 0;

        const bool gotSize = SDL_GetWindowSizeInPixels(window, &width, &height);

        ENGINE_CORE_ASSERT(gotSize, "Failed to query window size!");

        if (width <= 0 || height <= 0)
            return false;

        const VkDevice device = m_VKDevice.GetLogicalDevice();

        VkResult res = vkDeviceWaitIdle(device);
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to wait before swapchain recreation!");

        for (const auto& frame : m_FrameResources)
        {
            res = vkResetCommandBuffer(frame->GetCommandBuffer(), 0);
            ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to reset command buffer before swappchain recreation!");
        }

        const size_t oldImageCount = m_Swapchain.GetImageViews().size();
        const VkFormat oldFormat = m_Swapchain.GetFormat();
        const VkSampleCountFlagBits oldSamples = m_MSAASamples;

        m_Framebuffers.clear();
        m_DepthImages.clear();
        m_ColorImages.clear();

        m_Swapchain.Shutdown();
        m_Swapchain.Init(m_Window, m_VKDevice, m_Surface);

        const VkFormat newFormat = m_Swapchain.GetFormat();

        m_MSAASamples = m_VKDevice.FindSupportedSampleCount(
            m_Swapchain.GetFormat(),
            m_DepthFormat);

        const bool pipelineChanged = 
            newFormat != oldFormat ||
            m_MSAASamples != oldSamples;

        if (pipelineChanged)
        {
            m_Pipeline.Shutdown();
            CreatePipeline();
        }

        CreateColorResources();
        CreateDepthResources();
        CreateFramebuffers();

        m_SwapchainNeedsRebuild = false;

        ENGINE_LOG_INFO("Swapchain recreated!");

        const auto support = VulkanSwapChain::QuerySwapChainSupport(
            m_VKDevice.GetPhysicalDevice(),
            m_Surface);
        const uint32_t minImageCount = std::max(2u, support.capabilities.minImageCount);
        const bool imageCountChanged = oldImageCount != m_Swapchain.GetImageViews().size();

        if (m_ImGuiRenderer &&
            (pipelineChanged || 
            imageCountChanged 
            || minImageCount != m_UIMinImageCount))
        {
            m_UIRendererNeedsRebuild = true;
        }
        return true;
    }

    void VulkanContext::CreateDepthResources()
    {
        ENGINE_CORE_ASSERT(m_DepthImages.empty(), "Destroy old depth images before creating new ones!");
        ENGINE_CORE_ASSERT(m_DepthFormat != VK_FORMAT_UNDEFINED, "Select a depth format before creating depth images!");

        const VkDevice device = m_VKDevice.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = m_VKDevice.GetPhysicalDevice();
        const VkExtent2D extent = m_Swapchain.GetExtent();
        const size_t imageCount = m_Swapchain.GetImageViews().size();

        m_DepthImages.reserve(imageCount);

        for (size_t i = 0; i < imageCount; i++)
        {
            m_DepthImages.push_back(CreateUnique<VulkanImage>(
                device,
                physicalDevice,
                extent.width,
                extent.height,
                m_DepthFormat,
                VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
                VK_IMAGE_ASPECT_DEPTH_BIT,
                1,
                m_MSAASamples
            ));
        }
    }

    void VulkanContext::CreateColorResources()
    {
        ENGINE_CORE_ASSERT(m_ColorImages.empty(), "Destroy old color images first!");

        if (m_MSAASamples == VK_SAMPLE_COUNT_1_BIT)
            return;

        const VkExtent2D extent = m_Swapchain.GetExtent();
        const size_t imageCount = m_Swapchain.GetImageViews().size();

        m_ColorImages.reserve(imageCount);

        for(size_t i = 0; i< imageCount; i++)
        {
            m_ColorImages.push_back(CreateUnique<VulkanImage>(
                m_VKDevice.GetLogicalDevice(),
                m_VKDevice.GetPhysicalDevice(),
                extent.width,
                extent.height,
                m_Swapchain.GetFormat(),
                VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
                VK_IMAGE_ASPECT_COLOR_BIT,
                1,
                m_MSAASamples
            ));
        }
    }

    void VulkanContext::CreateOffscreenResources()
    {
        constexpr VkFormat colorFormat = VK_FORMAT_R8G8B8A8_SRGB;

        m_OffscreenSamples = m_VKDevice.FindSupportedSampleCount(colorFormat, m_DepthFormat);

        m_MaxOffscreenExtent = m_VKDevice.FindRenderTargetExtentLimit(
            colorFormat,
            m_DepthFormat,
            m_OffscreenSamples);

        m_OffscreenExtent = ClampSceneExtent(m_OffscreenExtent);

        auto shader = CreateShared<VulkanShader>(
            m_VKDevice.GetLogicalDevice(),
            "assets/shaders/Light.glsl");

        m_OffscreenPipeline.Init(
            m_VKDevice.GetLogicalDevice(),
            colorFormat,
            m_DepthFormat,
            m_OffscreenSamples,
            *shader,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        CreateOffscreenTargets();
    }

    void VulkanContext::CreateOffscreenTargets()
    {
        for (auto& target : m_OffscreenTargets)
        {
            target = CreateUnique<VulkanRenderTarget>(
                m_VKDevice,
                m_OffscreenPipeline.GetRenderPass(),
                m_OffscreenExtent,
                m_DepthFormat,
                m_OffscreenSamples);
        }
    }
}