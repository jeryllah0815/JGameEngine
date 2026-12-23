#include "pch.h"
#include "VulkanContext.h"

#include <array>
#include <cmath>
#include <format>
#include <algorithm>
#include <SDL3/SDL_vulkan.h>
#include <SDL3/SDL_timer.h>
#include <imgui.h>

#include "Debug/Profiler.h"
#include "Core/Window.h"
#include "Graphics/RenderFrameData.h"
#include "VulkanMesh.h"
#include "VulkanShader.h"
#include "VulkanTexture2D.h"
#include "VulkanMaterial.h"
#include "VulkanImGuiRenderer.h"

namespace Core
{
    VulkanContext::VulkanContext() = default;

    VulkanContext::~VulkanContext()
    {
        Shutdown();
    }

    void VulkanContext::Init(Window* window)
    {
        m_Window = window;
        if (volkInitialize() != VK_SUCCESS)
            ENGINE_CORE_ASSERT(false, "Failed to initialize Volk!");

        CreateInstance();
        volkLoadInstance(m_Instance);
        m_Validator.InitializeDebugMessenger(m_Instance);

        if (!SDL_Vulkan_CreateSurface(window->GetSDLWindow(), m_Instance, nullptr, &m_Surface))
            ENGINE_CORE_ASSERT(false,
                               std::format("Failed to create cross-platform Vulkan Surface: {0}", SDL_GetError()));

        ENGINE_LOG_INFO("Vulkan instance created successfully!");

        m_Device.Init(m_Instance, m_Surface);

        const auto& queueFamilies = m_Device.GetQueueFamilies();

        const auto support = VulkanSwapchain::QuerySwapchainSupport(m_Device.GetPhysicalDevice(), m_Surface);
        const auto extent = VulkanSwapchain::ChooseSwapExtent(*m_Window, support.capabilities);
        m_Swapchain.Init(m_Device, m_Surface, support, extent);

        m_SwapchainRenderPass.Init(m_Device.GetLogicalDevice(), m_Swapchain.GetFormat());

        CreateFramebuffers();
        CreateOffscreenResources();

        for (auto& frame : m_FrameResources)
        {
            frame = CreateUnique<VulkanFrameResource>(m_Device.GetLogicalDevice(),
                                                      m_Device.GetPhysicalDevice(),
                                                      queueFamilies.graphicsFamily.value(),
                                                      m_OffscreenPipeline.GetCameraDescriptorSetLayout());
        }

        m_CurrentFrame = 0;
    }

    void VulkanContext::RenderFrame(const std::span<const DrawCommand> draws, const RenderFrameData& frameData)
    {
        ENGINE_PROFILE_FUNCTION();

        SDL_Window* window = m_Window->GetSDLWindow();

        int width = 0;
        int height = 0;

        const bool gotSize = SDL_GetWindowSizeInPixels(window, &width, &height);

        ENGINE_CORE_ASSERT(gotSize, "Failed to query window pixel size!");

        bool renderMainWindow =
            !(SDL_GetWindowFlags(window) & (SDL_WINDOW_MINIMIZED | SDL_WINDOW_HIDDEN)) && width > 0 && height > 0;

        if (renderMainWindow && m_SwapchainUpdate != SwapchainUpdate::None)
        {
            const auto extent = m_Swapchain.GetExtent();

            if (m_SwapchainUpdate == SwapchainUpdate::Resize &&
                extent.width == static_cast<uint32_t>(width) &&
                extent.height == static_cast<uint32_t>(height))
            {
                m_SwapchainUpdate = SwapchainUpdate::None;
            }
            else if (m_SwapchainUpdate == SwapchainUpdate::OutOfDate ||
                     SDL_GetTicks() >= m_NextResizeMs)
            {
                renderMainWindow = RecreateSwapchain();
            }
        }

        if (m_UIRendererNeedsRebuild)
            return;

        auto& frame = *m_FrameResources[m_CurrentFrame];

        const VkSemaphore imageAvailable = frame.GetImageAvailableSemaphore();

        uint32_t imageIndex = 0;
        bool isSuboptimal = false;
        VkResult res = VK_SUCCESS;

        if (renderMainWindow)
        {
            res = m_Swapchain.AcquireNextImage(imageAvailable, imageIndex);

            if (res == VK_ERROR_OUT_OF_DATE_KHR)
            {
                m_SwapchainUpdate = SwapchainUpdate::OutOfDate;
                renderMainWindow = false;
            }
            else
            {
                ENGINE_CORE_ASSERT(res == VK_SUCCESS || res == VK_SUBOPTIMAL_KHR, "Failed to acquire swapchain image!");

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
        uniforms.LightIntensity = Math::Vec4{frameData.LightColor, frameData.LightIntensity};
        uniforms.CameraPosition = Math::Vec4{frameData.CameraPosition, 1.0f};
        frame.UpdateUniformBuffer(uniforms);

        RecordCommandBuffer(imageIndex, frame, draws, renderMainWindow);

        const VkCommandBuffer commandBuffer = frame.GetCommandBuffer();
        const VkSemaphore renderFinished =
            renderMainWindow ? m_Swapchain.GetRenderFinishedSemaphore(imageIndex) : VK_NULL_HANDLE;

        const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = renderMainWindow ? 1u : 0u;
        submitInfo.pWaitSemaphores = renderMainWindow ? &imageAvailable : nullptr;
        submitInfo.pWaitDstStageMask = renderMainWindow ? &waitStage : nullptr;
        submitInfo.signalSemaphoreCount = renderMainWindow ? 1u : 0u;
        submitInfo.pSignalSemaphores = renderMainWindow ? &renderFinished : nullptr;

        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        const bool deferFrameFence = ImGui::GetPlatformIO().Viewports.Size > 1;
        frame.ResetFence();

        {
            ENGINE_PROFILE_SCOPE("vkQueueSubmit");
            res = vkQueueSubmit(
                m_Device.GetGraphicsQueue(),
                1,
                &submitInfo,
                deferFrameFence
                    ? VK_NULL_HANDLE
                    : frame.GetFrameFence());
        }

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to submit graphics commands!");

        if (renderMainWindow)
        {
            res = m_Swapchain.Present(m_Device.GetPresentQueue(), imageIndex);

            if (res == VK_ERROR_OUT_OF_DATE_KHR)
            {
                m_SwapchainUpdate = SwapchainUpdate::OutOfDate;
            }
            else if (res == VK_SUBOPTIMAL_KHR ||
                    (res == VK_SUCCESS && isSuboptimal))
            {
                m_SwapchainUpdate = SwapchainUpdate::Suboptimal;
            }
            else
            {
                ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to present swapchain image!");
            }
        }

        RenderPlatformWindows();

        if (deferFrameFence)
        {
            ENGINE_PROFILE_SCOPE("Signal frame fence");

            res = vkQueueSubmit(
                m_Device.GetGraphicsQueue(),
                0,
                nullptr,
                frame.GetFrameFence());

            ENGINE_CORE_ASSERT(
                res == VK_SUCCESS,
                "Failed to submit frame fence!");
        }

        m_CurrentFrame = (m_CurrentFrame + 1) % s_MaxFramesInFlight;
    }

    void VulkanContext::WaitIdle()
    {
        ENGINE_PROFILE_FUNCTION();

        const VkDevice device = m_Device.GetLogicalDevice();
        if (device == VK_NULL_HANDLE)
            return;

        const VkResult result = vkDeviceWaitIdle(device);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to wait for device idle!");
    }

    void VulkanContext::Shutdown()
    {
        if (m_Instance == VK_NULL_HANDLE)
            return;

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

        m_SwapchainRenderPass.Shutdown();
        m_Swapchain.Shutdown();
        m_Device.Shutdown();

        vkDestroySurfaceKHR(m_Instance, m_Surface, nullptr);
        m_Surface = VK_NULL_HANDLE;

        m_Validator.ShutdownDebugMessenger(m_Instance);

        vkDestroyInstance(m_Instance, nullptr);
        m_Instance = VK_NULL_HANDLE;
    }

    void VulkanContext::RequestResize()
    {
        if (m_SwapchainUpdate == SwapchainUpdate::None)
            m_SwapchainUpdate = SwapchainUpdate::Resize;
    }

    void VulkanContext::RequestSceneResize(uint32_t width, uint32_t height)
    {
        if (width == 0 || height == 0)
            return;

        const auto extent = ClampSceneExtent({width, height});
        const bool unchanged = extent.width == m_OffscreenExtent.width && extent.height == m_OffscreenExtent.height;

        m_PendingOffscreenExtent = unchanged ? VkExtent2D{} : extent;
    }

    void VulkanContext::PrepareFrame()
    {
        ENGINE_PROFILE_FUNCTION();

        m_FrameResources[m_CurrentFrame]->WaitUntilAvailable();

        ApplyPendingSceneResize();
    }

    void VulkanContext::InitUI()
    {
        ENGINE_CORE_ASSERT(m_ImGuiRenderer == nullptr, "Vulkan UI renderer is already initialized!");

        const auto& queueFamilies = m_Device.GetQueueFamilies();

        VkBool32 presentationSupported = VK_FALSE;

        const VkResult presentationResult = vkGetPhysicalDeviceSurfaceSupportKHR(
            m_Device.GetPhysicalDevice(), queueFamilies.graphicsFamily.value(), m_Surface, &presentationSupported);

        ENGINE_CORE_ASSERT(presentationResult == VK_SUCCESS && presentationSupported == VK_TRUE,
                           "ImGui platform windows require a graphics queue with presentation support!");

        VulkanImGuiRendererSpecification specification{};
        specification.Instance = m_Instance;
        specification.PhysicalDevice = m_Device.GetPhysicalDevice();
        specification.Device = m_Device.GetLogicalDevice();

        specification.QueueFamily = queueFamilies.graphicsFamily.value();
        specification.Queue = m_Device.GetGraphicsQueue();

        specification.RenderPass = m_SwapchainRenderPass.GetHandle();
        specification.ColorFormat = m_Swapchain.GetFormat();
        specification.MinImageCount = std::max(2u, m_Swapchain.GetMinImageCount());
        specification.ImageCount = static_cast<uint32_t>(m_Swapchain.GetImageViews().size());

        m_ImGuiRenderer = CreateUnique<VulkanImGuiRenderer>();
        m_ImGuiRenderer->Init(specification);

        m_UIMinImageCount = specification.MinImageCount;
        m_UIRendererNeedsRebuild = false;
    }

    void VulkanContext::ShutdownUI()
    {
        if (!m_ImGuiRenderer)
            return;

        WaitIdle();
        m_ImGuiRenderer.reset();
    }

    Unique<Texture2D> VulkanContext::CreateTexture2D(const ImageData& imageData, TextureColorSpace colorSpace)
    {
        return VulkanTexture2D::Create(m_Device, imageData, colorSpace);
    }

    Unique<Mesh> VulkanContext::CreateMesh(const MeshData& meshData)
    {
        return CreateUnique<VulkanMesh>(m_Device, meshData);
    }

    Unique<Material> VulkanContext::CreateMaterial(const Texture2D& texture,
                                                   const Texture2D& normalTexture,
                                                   const MaterialProperties& properties)
    {
        const auto* vulkanTexture = dynamic_cast<const VulkanTexture2D*>(&texture);
        const auto* vulkanNormalTexture = dynamic_cast<const VulkanTexture2D*>(&normalTexture);
        ENGINE_CORE_ASSERT(vulkanTexture != nullptr && vulkanNormalTexture != nullptr,
                           "Vulkan material requires a VulkanTexture2D!");

        return CreateUnique<VulkanMaterial>(m_Device.GetLogicalDevice(),
                                            m_OffscreenPipeline.GetTextureDescriptorSetLayout(),
                                            vulkanTexture->GetImageView(),
                                            vulkanTexture->GetSampler(),
                                            vulkanNormalTexture->GetImageView(),
                                            vulkanNormalTexture->GetSampler(),
                                            properties);
    }

    bool VulkanContext::NeedsUIRebuild() const
    {
        return m_UIRendererNeedsRebuild;
    }

    const Texture2D& VulkanContext::GetSceneColorTexture() const
    {
        const auto& target = m_OffscreenTargets[m_CurrentFrame];
        ENGINE_CORE_ASSERT(target != nullptr, "Scene color texture requires an initialized render target!");

        return target->GetColorTexture();
    }

    UIRenderer& VulkanContext::GetUIRenderer()
    {
        ENGINE_CORE_ASSERT(m_ImGuiRenderer != nullptr, "Vulkan UI renderer is not initialized!");

        return *m_ImGuiRenderer;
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

    void VulkanContext::RecordCommandBuffer(uint32_t imageIndex,
                                            VulkanFrameResource& frame,
                                            std::span<const DrawCommand> draws,
                                            bool renderMainWindow)
    {
        ENGINE_PROFILE_FUNCTION();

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

        RecordScenePass(commandBuffer, m_OffscreenPipeline, target.GetFramebuffer(), m_OffscreenExtent, frame, draws);

        if (renderMainWindow)
            RecordUIPass(commandBuffer, imageIndex);

        res = vkEndCommandBuffer(commandBuffer);
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to end command buffer!");
    }

    void VulkanContext::RecordScenePass(VkCommandBuffer commandBuffer,
                                        const VulkanPipeline& pipeline,
                                        VkFramebuffer framebuffer,
                                        VkExtent2D extent,
                                        const VulkanFrameResource& frame,
                                        std::span<const DrawCommand> draws)
    {
        ENGINE_PROFILE_FUNCTION();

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
            commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline.GetPipelineLayout(), 0, 1, &cameraSet, 0, nullptr);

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
            vkCmdBindDescriptorSets(commandBuffer,
                                    VK_PIPELINE_BIND_POINT_GRAPHICS,
                                    pipeline.GetPipelineLayout(),
                                    1,
                                    1,
                                    &materialSet,
                                    0,
                                    nullptr);
            vkCmdPushConstants(commandBuffer,
                               pipeline.GetPipelineLayout(),
                               VK_SHADER_STAGE_VERTEX_BIT,
                               0,
                               static_cast<uint32_t>(sizeof(Math::Mat4)),
                               &draw.Model);

            const MaterialProperties& properties = material->GetProperties();
            const Math::Vec4 surfaceParameters{
                properties.SpecularStrength, properties.Shininess, properties.NormalStrength, 0.0f};
            vkCmdPushConstants(commandBuffer,
                               pipeline.GetPipelineLayout(),
                               VK_SHADER_STAGE_FRAGMENT_BIT,
                               static_cast<uint32_t>(sizeof(Math::Mat4)),
                               static_cast<uint32_t>(sizeof(surfaceParameters)),
                               &surfaceParameters);

            vkCmdDrawIndexed(commandBuffer, mesh->GetIndexCount(), 1, 0, 0, 0);
        }

        vkCmdEndRenderPass(commandBuffer);
    }

    void VulkanContext::RecordUIPass(VkCommandBuffer commandBuffer, uint32_t imageIndex)
    {
        ENGINE_PROFILE_FUNCTION();

        ENGINE_CORE_ASSERT(m_ImGuiRenderer != nullptr, "Vulkan UI renderer is not initialized!");

        VkClearValue clearValue{};
        clearValue.color = {{0.0f, 0.0f, 0.0f, 1.0f}};

        VkRenderPassBeginInfo passInfo{};
        passInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        passInfo.renderPass = m_SwapchainRenderPass.GetHandle();
        passInfo.framebuffer = m_Framebuffers[imageIndex]->GetHandle();
        passInfo.renderArea.offset = {0, 0};
        passInfo.renderArea.extent = m_Swapchain.GetExtent();
        passInfo.clearValueCount = 1;
        passInfo.pClearValues = &clearValue;

        vkCmdBeginRenderPass(commandBuffer, &passInfo, VK_SUBPASS_CONTENTS_INLINE);

        ImDrawData* drawData = ImGui::GetDrawData();

        const auto extent = passInfo.renderArea.extent;
        const ImVec2 originalScale = drawData->FramebufferScale;

        if (drawData->DisplaySize.x > 0.0f && drawData->DisplaySize.y > 0.0f)
        {
            drawData->FramebufferScale = ImVec2{
                static_cast<float>(extent.width) / drawData->DisplaySize.x,
                static_cast<float>(extent.height) / drawData->DisplaySize.y
            };

            m_ImGuiRenderer->Render(drawData, commandBuffer);

            drawData->FramebufferScale = originalScale;
        }

        vkCmdEndRenderPass(commandBuffer);
    }

    void VulkanContext::CreateFramebuffers()
    {
        ENGINE_CORE_ASSERT(m_Framebuffers.empty(), "Destroy old framebuffers before creating new ones");

        const auto views = m_Swapchain.GetImageViews();

        m_Framebuffers.reserve(views.size());

        for (VkImageView view : views)
        {
            const std::array<VkImageView, 1> attachments{view};

            m_Framebuffers.push_back(CreateUnique<VulkanFramebuffer>(
                m_Device.GetLogicalDevice(), m_SwapchainRenderPass.GetHandle(), attachments, m_Swapchain.GetExtent()));
        }
    }

    bool VulkanContext::RecreateSwapchain()
    {
        ENGINE_PROFILE_FUNCTION();

        SDL_Window* window = m_Window->GetSDLWindow();

        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
            return false;

        const auto support = VulkanSwapchain::QuerySwapchainSupport(m_Device.GetPhysicalDevice(), m_Surface);

        const auto extent = VulkanSwapchain::ChooseSwapExtent(*m_Window, support.capabilities);

        if (extent.width == 0 || extent.height == 0)
            return false;

        WaitIdle();

        for (const auto& frame : m_FrameResources)
        {
            const VkResult res = vkResetCommandBuffer(frame->GetCommandBuffer(), 0);
            ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to reset command buffer before swapchain recreation!");
        }

        const size_t oldImageCount = m_Swapchain.GetImageViews().size();
        const VkFormat oldFormat = m_Swapchain.GetFormat();

        m_Framebuffers.clear();

        m_Swapchain.Shutdown();
        m_Swapchain.Init(m_Device, m_Surface, support, extent);

        const VkFormat newFormat = m_Swapchain.GetFormat();
        const bool formatChanged = newFormat != oldFormat;

        if (formatChanged)
        {
            m_SwapchainRenderPass.Shutdown();
            m_SwapchainRenderPass.Init(m_Device.GetLogicalDevice(), newFormat);
        }

        CreateFramebuffers();

        const uint32_t minImageCount = std::max(2u, m_Swapchain.GetMinImageCount());

        const bool imageCountChanged = oldImageCount != m_Swapchain.GetImageViews().size();

        if (m_ImGuiRenderer && (formatChanged || imageCountChanged || minImageCount != m_UIMinImageCount))
        {
            m_UIRendererNeedsRebuild = true;
        }

        m_SwapchainUpdate = SwapchainUpdate::None;
        m_NextResizeMs = SDL_GetTicks() + s_ResizeIntervalMs;

        ENGINE_LOG_INFO(
            "Swapchain recreated at {}x{}",
            extent.width,
            extent.height);

        return true;
    }

    void VulkanContext::CreateOffscreenResources()
    {
        auto& specification = m_OffscreenSpecification;

        specification.DepthFormat = m_Device.FindDepthFormat();

        specification.Samples = m_Device.FindSupportedSampleCount(specification.ColorFormat, specification.DepthFormat);

        m_MaxOffscreenExtent = m_Device.FindRenderTargetExtentLimit(
            specification.ColorFormat, specification.DepthFormat, specification.Samples);

        m_OffscreenExtent = ClampSceneExtent(m_OffscreenExtent);

        auto shader = CreateShared<VulkanShader>(m_Device.GetLogicalDevice(), "assets/shaders/Light.glsl");

        m_OffscreenPipeline.Init(m_Device.GetLogicalDevice(),
                                 specification.ColorFormat,
                                 specification.DepthFormat,
                                 specification.Samples,
                                 *shader,
                                 VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        for (auto& target : m_OffscreenTargets)
            target = CreateOffscreenTarget();
    }

    Unique<VulkanRenderTarget> VulkanContext::CreateOffscreenTarget()
    {
        return CreateUnique<VulkanRenderTarget>(
            m_Device,
            m_OffscreenPipeline.GetRenderPass(),
            m_OffscreenExtent,
            m_OffscreenSpecification);
    }

    void VulkanContext::ApplyPendingSceneResize()
    {
        const auto now = SDL_GetTicks();

        if (m_PendingOffscreenExtent.width > 0 &&
            m_PendingOffscreenExtent.height > 0 &&
            now >= m_NextSceneResizeMs)
        {
            m_OffscreenExtent = m_PendingOffscreenExtent;
            m_PendingOffscreenExtent = {};

            m_NextSceneResizeMs = now + s_ResizeIntervalMs;
        }

        const auto& texture = GetSceneColorTexture();

        if (texture.GetWidth() == m_OffscreenExtent.width &&
            texture.GetHeight() == m_OffscreenExtent.height)
        {
            return;
        }

        ENGINE_PROFILE_FUNCTION();

        if (m_ImGuiRenderer)
            m_ImGuiRenderer->UnregisterTexture(texture);

        auto& target = m_OffscreenTargets[m_CurrentFrame];

        target.reset();
        target = CreateOffscreenTarget();
    }

    VkExtent2D VulkanContext::ClampSceneExtent(VkExtent2D extent) const
    {
        if (extent.width == 0 || extent.height == 0)
            return {};

        ENGINE_CORE_ASSERT(m_MaxOffscreenExtent.width > 0 && m_MaxOffscreenExtent.height > 0,
                           "Scene extent limits are not initialized!");

        const double scale = std::min({1.0,
                                       static_cast<double>(m_MaxOffscreenExtent.width) / extent.width,
                                       static_cast<double>(m_MaxOffscreenExtent.height) / extent.height});

        return {std::clamp(static_cast<uint32_t>(std::floor(extent.width * scale)), 1u, m_MaxOffscreenExtent.width),
                std::clamp(static_cast<uint32_t>(std::floor(extent.height * scale)), 1u, m_MaxOffscreenExtent.height)};
    }

    void VulkanContext::RenderPlatformWindows()
    {
        ENGINE_PROFILE_FUNCTION();

        if (!(ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable))
            return;

        {
            ENGINE_PROFILE_SCOPE("ImGui::UpdatePlatformWindows");

            ImGui::UpdatePlatformWindows();
        }

        if (ImGui::GetPlatformIO().Viewports.Size <= 1)
            return;

        {
            ENGINE_PROFILE_SCOPE("ImGui::RenderPlatformWindowsDefault");

            ImGui::RenderPlatformWindowsDefault();
        }
    }

}
