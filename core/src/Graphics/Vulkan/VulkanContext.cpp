#include "pch.h"
#include "VulkanContext.h"

#include <cmath>
#include <array>
#include <SDL3/SDL_vulkan.h>

#include "Graphics/Vertex.h"
#include "VulkanUtility.h"
#include "Math/MatrixFunctions.h"
#include "VulkanImage.h"
#include "Graphics/ImageLoader.h"
#include "VulkanTexture2D.h"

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

        CreatePipeline();
        CreateDepthResources();
        CreateFramebuffers();

        for (auto& frame : m_FrameResources)
        {
            frame = CreateUnique<VulkanFrameResource>(
                m_VKDevice.GetLogicalDevice(), 
                m_VKDevice.GetPhysicalDevice(), 
                queueFamilies.graphicsFamily.value(),
                m_Pipeline.GetDescriptorSetLayout());
        }
        m_CurrentFrame = 0;

        CreateVertexBuffer();
        CreateIndexBuffer();

        m_AnimationStartTime = std::chrono::steady_clock::now();

        const auto imageData = ImageLoader::LoadRGBA8("assets/textures/cat.jpg");

        auto texture = VulkanTexture2D::Create(m_VKDevice, imageData);
    
        for (auto& frame : m_FrameResources)
            frame->UpdateTextureDescriptor(texture->GetImageView(), texture->GetSampler());
        m_TestTexture = std::move(texture);
    }

    void VulkanContext::SwapBuffers()
    {
        SDL_Window* window = m_Window->GetSDLWindow();

        if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
        {
            m_SwapchainNeedsRebuild = true;
            return;
        }

        int width = 0;
        int height = 0;

        const bool gotSize = SDL_GetWindowSizeInPixels(
            window,
            &width,
            &height);

        ENGINE_CORE_ASSERT(
            gotSize,
            "Failed to query window pixel size!");

        if (width <= 0 || height <= 0)
        {
            m_SwapchainNeedsRebuild = true;
            return;
        }

        if (m_SwapchainNeedsRebuild && !RecreateSwapchain())
            return;
        
        auto& frame = *m_FrameResources[m_CurrentFrame];
        frame.WaitUntilAvailable();

        const VkSemaphore imageAvailable = frame.GetImageAvailableSemaphore();

        uint32_t imageIndex = 0;

        VkResult res = m_Swapchain.AcquireNextImage(imageAvailable, imageIndex);
        if (res == VK_ERROR_OUT_OF_DATE_KHR)
        {
            m_SwapchainNeedsRebuild = true;
            ENGINE_LOG_WARN("Swapchain requires rebuild! Rendering paused.");
            return;
        }

        ENGINE_CORE_ASSERT(res == VK_SUCCESS || res == VK_SUBOPTIMAL_KHR, "Failed to acquire swapchain image"); 

        const bool isSuboptimal = res == VK_SUBOPTIMAL_KHR;

        const VkExtent2D extent = m_Swapchain.GetExtent();
        const float aspectRatio = static_cast<float>(extent.width) / static_cast<float>(extent.height);
        
        const auto now = std::chrono::steady_clock::now();
        const double elapsedSeconds = std::chrono::duration<double>(now - m_AnimationStartTime).count();
        constexpr double rotationDegreesPerSecond = 90.0;
        const float angleDegrees = static_cast<float>(std::fmod(elapsedSeconds * rotationDegreesPerSecond, 360.0));

        UniformBufferObject uniforms{};

        uniforms.Model = Math::CreateRotationY(Math::ToRadians(angleDegrees));

        uniforms.View = Math::CreateLookAt(
            Math::Vec3{1.5f, 1.0f, 2.0f},
            Math::Vec3{0.0f, 0.0f, 0.0f},
            Math::Vec3{0.0f, 1.0f, 0.0f}
        );
        uniforms.Projection = Math::CreatePerspectiveZeroToOne(
            Math::ToRadians(45.0f),
            aspectRatio,
            0.1f,
            10.f
        );
        uniforms.Projection[1][1] *= -1.0f;
        frame.UpdateUniformBuffer(uniforms);
        
        RecordCommandBuffer(imageIndex, frame);

        const VkCommandBuffer commandbuffer = frame.GetCommandBuffer();
        const VkSemaphore renderFinished = m_Swapchain.GetRenderFinishedSemaphore(imageIndex);
        const VkPipelineStageFlags waitStage =
            VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT |
            VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.waitSemaphoreCount = 1;
        submitInfo.pWaitSemaphores = &imageAvailable;
        submitInfo.pWaitDstStageMask = &waitStage;

        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandbuffer;

        submitInfo.signalSemaphoreCount =1;
        submitInfo.pSignalSemaphores = &renderFinished;

        frame.ResetFence();
        res = vkQueueSubmit(m_VKDevice.GetGraphicsQueue(), 1, &submitInfo, frame.GetFrameFence());
        
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to submit graphics commands!");

        res = m_Swapchain.Present(m_VKDevice.GetPresentQueue(), imageIndex);
        if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR)
            m_SwapchainNeedsRebuild = true;
        else
            ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to present swapchain image!");

        if (isSuboptimal)
            m_SwapchainNeedsRebuild = true;

        if (m_SwapchainNeedsRebuild)
            ENGINE_LOG_WARN("Swapchain requires rebuild! Rendering paused.");
    
        m_CurrentFrame = (m_CurrentFrame + 1) % s_MaxFramesInFlight;
    }
    
    void VulkanContext::Shutdown()
    {
        if (m_Instance == VK_NULL_HANDLE) return;

        ENGINE_LOG_INFO("Shutting down Vulkan context...");
        
        const VkDevice device = m_VKDevice.GetLogicalDevice();
        if(device != VK_NULL_HANDLE)
        {
            const VkResult res = vkDeviceWaitIdle(device);
            ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to wait for device shutdown!");
        }

        for (auto& frame : m_FrameResources)
            frame.reset();
        m_CurrentFrame = 0;        
        
        m_TestTexture.reset(); 

        m_IndexBuffer.reset();
        m_IndexCount = 0;
        m_VertexBuffer.reset();
        m_Framebuffers.clear();
        m_DepthImages.clear();

        m_Pipeline.Shutdown();
        m_Swapchain.Shutdown();
        m_VKDevice.Shutdown();

        vkDestroySurfaceKHR(m_Instance, m_Surface, nullptr);
        m_Surface = VK_NULL_HANDLE;

        m_Validator.ShutdownDebugMessenger(m_Instance);

        vkDestroyInstance(m_Instance, nullptr);
        m_Instance = VK_NULL_HANDLE;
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

    Unique<Texture2D> VulkanContext::CreateTexture2D(const ImageData& imageData)
    {
        return VulkanTexture2D::Create(m_VKDevice, imageData);
    }

    void VulkanContext::RecordCommandBuffer(uint32_t imageIndex, VulkanFrameResource& frame)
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
        
        std::array<VkClearValue, 2> clearValues{};
        clearValues[0].color = {{0.0f, 0.0f, 0.0f, 1.0f}};
        clearValues[1].depthStencil = {1.0f, 0};

        VkRenderPassBeginInfo passInfo{};
        passInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        passInfo.renderPass = m_Pipeline.GetRenderPass();
        passInfo.framebuffer = m_Framebuffers[imageIndex]->GetHandle();
        passInfo.renderArea.offset = {0, 0};
        passInfo.renderArea.extent = m_Swapchain.GetExtent();
        passInfo.clearValueCount = static_cast<uint32_t>(clearValues.size());
        passInfo.pClearValues = clearValues.data();

        vkCmdBeginRenderPass(commandBuffer, &passInfo, VK_SUBPASS_CONTENTS_INLINE);

        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, m_Pipeline.GetHandle());
        
        const VkDescriptorSet descriptorSet = frame.GetDescriptorSet();
        vkCmdBindDescriptorSets(
            commandBuffer, 
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            m_Pipeline.GetPipelineLayout(),
            0,
            1, 
            &descriptorSet,
            0,
            nullptr);

        const VkExtent2D extent = m_Swapchain.GetExtent();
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

        const VkBuffer vertexBuffer = m_VertexBuffer->GetHandle();
        const VkDeviceSize offset = 0;
        
        vkCmdBindVertexBuffers(commandBuffer, 0, 1, &vertexBuffer, &offset);

        vkCmdBindIndexBuffer(commandBuffer, m_IndexBuffer->GetHandle(), 0, VK_INDEX_TYPE_UINT16);

        vkCmdDrawIndexed(commandBuffer, m_IndexCount, 1, 0, 0, 0);

        vkCmdEndRenderPass(commandBuffer);
        
        res = vkEndCommandBuffer(commandBuffer);
        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to end command buffer!");
    }

    void VulkanContext::CreatePipeline()
    {
        const VkDevice device = m_VKDevice.GetLogicalDevice(); 
        auto shader = CreateShared<VulkanShader>(device, "assets/shaders/Basic.glsl");
        m_Pipeline.Init(device, m_Swapchain.GetFormat(), m_DepthFormat, *shader);
    }

    void VulkanContext::CreateFramebuffers()
    {
        ENGINE_CORE_ASSERT(m_Framebuffers.empty(), "Destroy old framebuffers before creating new ones");
        
        const VkDevice device = m_VKDevice.GetLogicalDevice();
        const auto& imageViews = m_Swapchain.GetImageViews(); 
        const VkExtent2D extent = m_Swapchain.GetExtent();
        const VkRenderPass renderPass = m_Pipeline.GetRenderPass();

        ENGINE_CORE_ASSERT(imageViews.size() == m_DepthImages.size(), "Colour and depth attachment counts must match!");

        m_Framebuffers.reserve(imageViews.size());

        for (size_t i = 0; i < imageViews.size(); i++)
        {
            const std::array<VkImageView, 2> attachments = { imageViews[i], m_DepthImages[i]->GetView() };
            m_Framebuffers.push_back(CreateUnique<VulkanFramebuffer>(
                device,
                renderPass,
                attachments,
                extent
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

        const VkFormat oldFormat = m_Swapchain.GetFormat();

        m_Framebuffers.clear();
        m_DepthImages.clear();

        m_Swapchain.Shutdown();
        m_Swapchain.Init(m_Window, m_VKDevice, m_Surface);

        const VkFormat newFormat = m_Swapchain.GetFormat();

        if (newFormat != oldFormat)
        {
            m_Pipeline.Shutdown();
            CreatePipeline();
        }

        CreateDepthResources();
        CreateFramebuffers();

        m_SwapchainNeedsRebuild = false;

        ENGINE_LOG_INFO("Swapchain recreated!");

        return true;
    }

    void VulkanContext::CreateVertexBuffer()
    {
        const std::array<Vertex, 24> vertices = {{
            // Front (+Z)
            {{-0.5f, -0.5f,  0.5f}, {1, 1, 1}, {0, 1}},
            {{ 0.5f, -0.5f,  0.5f}, {1, 1, 1}, {1, 1}},
            {{ 0.5f,  0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
            {{-0.5f,  0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

            // Back (-Z)
            {{ 0.5f, -0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
            {{-0.5f, -0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
            {{-0.5f,  0.5f, -0.5f}, {1, 1, 1}, {1, 0}},
            {{ 0.5f,  0.5f, -0.5f}, {1, 1, 1}, {0, 0}},

            // Left (-X)
            {{-0.5f, -0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
            {{-0.5f, -0.5f,  0.5f}, {1, 1, 1}, {1, 1}},
            {{-0.5f,  0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
            {{-0.5f,  0.5f, -0.5f}, {1, 1, 1}, {0, 0}},

            // Right (+X)
            {{ 0.5f, -0.5f,  0.5f}, {1, 1, 1}, {0, 1}},
            {{ 0.5f, -0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
            {{ 0.5f,  0.5f, -0.5f}, {1, 1, 1}, {1, 0}},
            {{ 0.5f,  0.5f,  0.5f}, {1, 1, 1}, {0, 0}},

            // Top (+Y)
            {{-0.5f,  0.5f,  0.5f}, {1, 1, 1}, {0, 1}},
            {{ 0.5f,  0.5f,  0.5f}, {1, 1, 1}, {1, 1}},
            {{ 0.5f,  0.5f, -0.5f}, {1, 1, 1}, {1, 0}},
            {{-0.5f,  0.5f, -0.5f}, {1, 1, 1}, {0, 0}},

            // Bottom (-Y)
            {{-0.5f, -0.5f, -0.5f}, {1, 1, 1}, {0, 1}},
            {{ 0.5f, -0.5f, -0.5f}, {1, 1, 1}, {1, 1}},
            {{ 0.5f, -0.5f,  0.5f}, {1, 1, 1}, {1, 0}},
            {{-0.5f, -0.5f,  0.5f}, {1, 1, 1}, {0, 0}}
        }};
    
        const VkDeviceSize bufferSize = sizeof(Vertex) * vertices.size();
        
        const VkDevice device = m_VKDevice.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = m_VKDevice.GetPhysicalDevice();
        ENGINE_LOG_INFO("Selected depth format: {}", static_cast<int>(m_DepthFormat));
        VulkanBuffer stagingBuffer(
            device,
            physicalDevice, 
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        stagingBuffer.Upload(vertices.data(), bufferSize);

        m_VertexBuffer = CreateUnique<VulkanBuffer>(
            device,
            physicalDevice,
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        Vulkan::Utility::CopyBuffer(
            m_VKDevice, 
            stagingBuffer.GetHandle(),
            m_VertexBuffer->GetHandle(),
            bufferSize,
            VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
            VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT);
    }

    void VulkanContext::CreateIndexBuffer()
    {
        const std::array<uint16_t, 36> indices = {
            0,  1,  2,   2,  3,  0, // Front
            4,  5,  6,   6,  7,  4, // Back
            8,  9, 10,  10, 11,  8, // Left
            12, 13, 14,  14, 15, 12, // Right
            16, 17, 18,  18, 19, 16, // Top
            20, 21, 22,  22, 23, 20  // Bottom
        };

        m_IndexCount = static_cast<uint32_t>(indices.size());

        const VkDeviceSize bufferSize = sizeof(uint16_t) * indices.size();

        const VkDevice device = m_VKDevice.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = m_VKDevice.GetPhysicalDevice();

        VulkanBuffer stagingBuffer(
            device,
            physicalDevice, 
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        stagingBuffer.Upload(indices.data(), bufferSize);
        
        m_IndexBuffer = CreateUnique<VulkanBuffer>(
            device,
            physicalDevice,
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
        );

         Vulkan::Utility::CopyBuffer(
            m_VKDevice, 
            stagingBuffer.GetHandle(),
            m_IndexBuffer->GetHandle(),
            bufferSize,
            VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
            VK_ACCESS_INDEX_READ_BIT);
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
                VK_IMAGE_ASPECT_DEPTH_BIT
            ));
        }
    }
}