#include "pch.h"
#include "VulkanContext.h"
#include <SDL3/SDL_vulkan.h>

namespace Core
{
    VulkanContext::~VulkanContext()
    {
        Shutdown();
    }

    void VulkanContext::Init()
    {
        if(volkInitialize() != VK_SUCCESS)
        {
            ENGINE_LOG_ERROR("Failed to initialize Volk!");
            exit(-1);
        }

        CreateInstance();
        volkLoadInstance(m_Instance);
        ENGINE_LOG_INFO("Vulkan instance created successfully!");
    }

    void VulkanContext::SwapBuffers()
    {
    }
    
    void VulkanContext::Shutdown()
    {
        ENGINE_LOG_INFO("Shutting down Vulkan context...");
        vkDestroyInstance(m_Instance, nullptr);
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

        VkInstanceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        createInfo.pApplicationInfo = &appInfo;

        uint32_t sdlExtensionCount = 0;
        const char* const* sdlExtensions = SDL_Vulkan_GetInstanceExtensions(&sdlExtensionCount);
        if (!sdlExtensions) {
            ENGINE_LOG_ERROR("Failed to get Vulkan extensions from SDL: {0}", SDL_GetError());
            exit(-1);
        }

        createInfo.enabledExtensionCount = sdlExtensionCount;
        createInfo.ppEnabledExtensionNames = sdlExtensions;
        createInfo.enabledLayerCount = 0;
        createInfo.pNext = nullptr; 
         
        VkResult result = vkCreateInstance(&createInfo, nullptr, &m_Instance);

        if (result != VK_SUCCESS) {
            ENGINE_LOG_ERROR("Failed to create Vulkan instance: {0}", static_cast<int>(result));
            exit(-1);
        }
    }
}