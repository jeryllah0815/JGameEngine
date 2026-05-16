#pragma once
#include <volk.h>
#include <vector>

namespace Core
{
    class VulkanValidator
    {
    public:
        VulkanValidator() = default;
        ~VulkanValidator() = default;

        void PopulateExtsAndLayers(std::vector<const char*>& outExtensions, std::vector<const char*>& outLayers);
        void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo, VkInstanceCreateInfo& instanceCreateInfo);

        void InitializeDebugMessenger(VkInstance instance);
        void ShutdownDebugMessenger(VkInstance instance);

    private:
        bool CheckValidationLayerSupport() const;
        
        VkDebugUtilsMessengerCreateInfoEXT GetDefaultMessengerCreateInfo() const;

        static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
            VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
            VkDebugUtilsMessageTypeFlagsEXT messageType,
            const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
            void* pUserData);
    private:
        const static std::vector<const char*> validationLayers;
        VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;

        #ifdef NDEBUG
        const bool enableValidationLayers = false;
        #else
        const bool enableValidationLayers = true;
        #endif
    };
}