#include "pch.h"
#include "VulkanContext.h"

#include <cmath>
#include <array>
#include <SDL3/SDL_vulkan.h>

#include "Graphics/Vertex.h"
#include "VulkanUtility.h"
#include "Math/MatrixFunctions.h"
#include "VulkanCommandBuffer.h"
#include "VulkanImage.h"
#include "Graphics/ImageLoader.h"

namespace Core
{
    
    Unique<VulkanImage> CreateTestImage(const VkDevice device, const VkPhysicalDevice physicalDevice, uint32_t graphicFamily, VkQueue graphicQueue)
    {
        constexpr uint32_t width = 2, height = 2;
        constexpr std::array<uint8_t, 16> pixels = {
            255,   0,   0, 255, // Red
            0, 255,   0, 255, // Green
            0,   0, 255, 255, // Blue
            255, 255, 255, 255  // White
        };

        constexpr VkDeviceSize imageSize =
            pixels.size() * sizeof(std::uint8_t);

        VulkanBuffer stagingBuffer(
            device,
            physicalDevice,
            imageSize,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT |
                VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

        stagingBuffer.Upload(pixels.data(), imageSize);

        auto testImage = CreateUnique<VulkanImage>(
            device,
            physicalDevice,
            width,
            height,
            VK_FORMAT_R8G8B8A8_SRGB,
            VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
            VK_IMAGE_ASPECT_COLOR_BIT);

        VulkanCommandBuffer commands(
            device,
            graphicFamily);

        const VkCommandBuffer commandBuffer = commands.GetHandle();

        VkCommandBufferBeginInfo beginInfo{};
        beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

        VkResult result = vkBeginCommandBuffer(
            commandBuffer,
            &beginInfo);

        ENGINE_CORE_ASSERT(
            result == VK_SUCCESS,
            "Failed to begin image-upload commands!");

        testImage->TransitionLayout(
            commandBuffer,
            VK_IMAGE_LAYOUT_UNDEFINED,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

        Vulkan::Utility::CopyBufferToImage(
            commandBuffer,
            stagingBuffer.GetHandle(),
            testImage->GetHandle(),
            width,
            height);

        testImage->TransitionLayout(
            commandBuffer,
            VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
            VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);

        result = vkEndCommandBuffer(commandBuffer);

        ENGINE_CORE_ASSERT(
            result == VK_SUCCESS,
            "Failed to end image-upload commands!");

        VkSubmitInfo submitInfo{};
        submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
        submitInfo.commandBufferCount = 1;
        submitInfo.pCommandBuffers = &commandBuffer;

        result = vkQueueSubmit(
            graphicQueue,
            1,
            &submitInfo,
            VK_NULL_HANDLE);

        ENGINE_CORE_ASSERT(
            result == VK_SUCCESS,
            "Failed to submit image-upload commands!");

        result = vkQueueWaitIdle(graphicQueue);

        ENGINE_CORE_ASSERT(
            result == VK_SUCCESS,
            "Failed to wait for image upload!");

        return testImage;
    }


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
        m_Swapchain.Init(window, m_VKDevice, m_Surface);

        CreatePipeline();
        CreateFramebuffers();

        const auto queueFamilies = m_VKDevice.FindQueueFamilies(m_VKDevice.GetPhysicalDevice());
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

        auto image = CreateTestImage(
            m_VKDevice.GetLogicalDevice(),
            m_VKDevice.GetPhysicalDevice(),
            queueFamilies.graphicsFamily.value(),
            m_VKDevice.GetGraphicsQueue()
        );

        m_TestTexture = CreateUnique<VulkanTexture2D>(m_VKDevice.GetLogicalDevice(), std::move(image));
    
        for (auto& frame : m_FrameResources)
            frame->UpdateTextureDescriptor(m_TestTexture->GetImageView(), m_TestTexture->GetSampler());
    
        const auto imageData = ImageLoader::LoadRGBA8("assets/textures/conor.png");
        ENGINE_LOG_INFO(
            "Decoded texture: {} x {}",
            imageData.Width,
            imageData.Height);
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

        uniforms.Model = Math::CreateRotationZ(
        Math::ToRadians(angleDegrees));

        uniforms.View = Math::CreateLookAt(
            Math::Vec3{0.0f, 0.0f, 2.0f},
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
        const VkPipelineStageFlags waitStage = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;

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
        
        VkClearValue clearColor{};
        clearColor.color.float32[0] = 0.0f;
        clearColor.color.float32[1] = 0.0f;
        clearColor.color.float32[2] = 0.0f;
        clearColor.color.float32[3] = 0.0f;

        VkRenderPassBeginInfo passInfo{};
        passInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        passInfo.renderPass = m_Pipeline.GetRenderPass();
        passInfo.framebuffer = m_Framebuffers[imageIndex]->GetHandle();
        passInfo.renderArea.offset = {0, 0};
        passInfo.renderArea.extent = m_Swapchain.GetExtent();
        passInfo.clearValueCount = 1;
        passInfo.pClearValues = &clearColor;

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
        m_Pipeline.Init(device, m_Swapchain.GetFormat(), *shader);
    }

    void VulkanContext::CreateFramebuffers()
    {
        ENGINE_CORE_ASSERT(m_Framebuffers.empty(), "Destroy old framebuffers before creating new ones");

        const VkDevice device = m_VKDevice.GetLogicalDevice();
        const auto& imageViews = m_Swapchain.GetImageViews(); 
        const VkExtent2D extent = m_Swapchain.GetExtent();
        const VkRenderPass renderPass = m_Pipeline.GetRenderPass();

        m_Framebuffers.reserve(imageViews.size());
        for (VkImageView imageView : imageViews)
            m_Framebuffers.push_back(CreateUnique<VulkanFramebuffer>(device, renderPass, imageView, extent));
        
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

        m_Swapchain.Shutdown();
        m_Swapchain.Init(m_Window, m_VKDevice, m_Surface);

        const VkFormat newFormat = m_Swapchain.GetFormat();

        if (newFormat != oldFormat)
        {
            m_Pipeline.Shutdown();
            CreatePipeline();
        }

        CreateFramebuffers();

        m_SwapchainNeedsRebuild = false;

        ENGINE_LOG_INFO("Swapchain recreated!");

        return true;
    }

    void VulkanContext::CreateVertexBuffer()
    {
        const std::array<Vertex, 4> vertices = {{
            {{-0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f}},
            {{ 0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}, {1.0f, 1.0f}},
            {{ 0.5f,  0.5f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}},
            {{-0.5f,  0.5f}, {1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}}
        }};
    
        const VkDeviceSize bufferSize = sizeof(Vertex) * vertices.size();
        
        const VkDevice device = m_VKDevice.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = m_VKDevice.GetPhysicalDevice();
        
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
        const std::array<uint16_t, 6> indices = {
            0, 1, 2,
            2, 3, 0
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
}