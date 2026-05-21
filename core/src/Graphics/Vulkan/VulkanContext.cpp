#include "pch.h"
#include "VulkanContext.h"
#include <SDL3/SDL_vulkan.h>

namespace Core
{
    int VulkanContext::GetFramebufferIndex(const Framebuffer* framebufferInstance)
    {
        if (!s_ActiveContext) return -1;
        
        for (size_t i = 0; i < s_ActiveContext->m_Framebuffers.size(); i++)
        {
            // If the raw pointer matches, we found our swapchain slice index!
            if (s_ActiveContext->m_Framebuffers[i].get() == framebufferInstance)
                return static_cast<int>(i);
        }
        return -1;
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
        if(volkInitialize() != VK_SUCCESS)
        {
            ENGINE_LOG_ERROR("Failed to initialize Volk!");
            exit(-1);
        }

        CreateInstance();
        volkLoadInstance(m_Instance);
        m_Validator.InitializeDebugMessenger(m_Instance);
        if (!SDL_Vulkan_CreateSurface(window->GetSDLWindow(), m_Instance, nullptr, &m_Surface))
        {
            ENGINE_LOG_ERROR("Failed to create cross-platform Vulkan Surface: {0}", SDL_GetError());
            exit(-1);
        }
        ENGINE_LOG_INFO("Vulkan instance created successfully!");

        m_VKDevice.Init(m_Instance, m_Surface);
        m_Swapchain.Init(window, m_Surface);

        Shared<VulkanShader> myShader = CreateShared<VulkanShader>("assets/shaders/Basic.glsl");
        m_Pipeline.Init(myShader);

        auto& imageViews = m_Swapchain.GetImageViews(); 
        m_Framebuffers.resize(imageViews.size());
        for (size_t i = 0; i < imageViews.size(); i++)
        {
            FramebufferSpecification spec;
            spec.Width = m_Swapchain.GetExtent().width;
            spec.Height = m_Swapchain.GetExtent().height;
            spec.IsSwapChainTarget = true;

            m_Framebuffers[i] = Framebuffer::Create(spec);
        }
    }

    void VulkanContext::SwapBuffers()
    {
    }
    
    void VulkanContext::Shutdown()
    {
        if (m_Instance == VK_NULL_HANDLE) return;

        ENGINE_LOG_INFO("Shutting down Vulkan context...");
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
            ENGINE_LOG_ERROR("Failed to get Vulkan extensions from SDL: {0}", SDL_GetError());
            exit(-1);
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
            ENGINE_LOG_ERROR("Failed to create Vulkan instance: {0}", static_cast<int>(result));
            exit(-1);
        }
    }
}