#include "pch.h"
#include "VulkanValidator.h"

#include <cstring>
#include <algorithm>

#include "VulkanUtility.h"

namespace Core
{
    void VulkanValidator::PopulateExtsAndLayers(std::vector<const char*>& outExtensions,
                                                std::vector<const char*>& outLayers)
    {
        if (m_EnableValidationLayers && !CheckValidationLayerSupport())
        {
            ENGINE_CORE_ASSERT(false, "Validation layers requested, but not available!");
        }

        if (m_EnableValidationLayers)
        {
            for (const char* layer : s_ValidationLayers)
                outLayers.push_back(layer);

            outExtensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
        }
    }

    void VulkanValidator::PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo,
                                                           VkInstanceCreateInfo& instanceCreateInfo)
    {
        if (!m_EnableValidationLayers)
        {
            instanceCreateInfo.pNext = nullptr;
            return;
        }

        createInfo = GetDefaultMessengerCreateInfo();
        instanceCreateInfo.pNext = &createInfo;
    }

    void VulkanValidator::InitializeDebugMessenger(VkInstance instance)
    {
        if (!m_EnableValidationLayers)
            return;

        VkDebugUtilsMessengerCreateInfoEXT createInfo = GetDefaultMessengerCreateInfo();

        if (vkCreateDebugUtilsMessengerEXT(instance, &createInfo, nullptr, &m_DebugMessenger) != VK_SUCCESS)
        {
            ENGINE_LOG_ERROR("Failed to set up runtime debug messenger!");
        }
    }

    void VulkanValidator::ShutdownDebugMessenger(VkInstance instance)
    {
        if (m_DebugMessenger != VK_NULL_HANDLE)
        {
            vkDestroyDebugUtilsMessengerEXT(instance, m_DebugMessenger, nullptr);
            m_DebugMessenger = VK_NULL_HANDLE;
        }
    }

    bool VulkanValidator::CheckValidationLayerSupport() const
    {
        const auto availableLayers = Vulkan::Utility::Enumerate<VkLayerProperties>(vkEnumerateInstanceLayerProperties);

        for (const char* layerName : s_ValidationLayers)
        {
            const bool layerFound = std::any_of(availableLayers.begin(),
                                                availableLayers.end(),
                                                [layerName](const VkLayerProperties& layer)
                                                { return std::strcmp(layerName, layer.layerName) == 0; });

            if (!layerFound)
                return false;
        }
        return true;
    }

    VkDebugUtilsMessengerCreateInfoEXT VulkanValidator::GetDefaultMessengerCreateInfo() const
    {
        VkDebugUtilsMessengerCreateInfoEXT createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;

        createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                                     VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT |
                                     VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;

        createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT |
                                 VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                 VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        createInfo.pfnUserCallback = DebugCallback;
        createInfo.pUserData = (void*)this;
        createInfo.pNext = nullptr;

        return createInfo;
    }

    VKAPI_ATTR VkBool32 VKAPI_CALL
    VulkanValidator::DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                                   VkDebugUtilsMessageTypeFlagsEXT messageType,
                                   const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                   void* pUserData)
    {
        if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT)
        {
            ENGINE_LOG_ERROR("Validation layer: {0}", pCallbackData->pMessage);
        }
        else if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT)
        {
            ENGINE_LOG_WARN("Validation layer: {0}", pCallbackData->pMessage);
        }
        else
        {
            ENGINE_LOG_INFO("Validation layer: {0}", pCallbackData->pMessage);
        }
        return VK_FALSE;
    }

}
