#pragma once
#include <volk.h>
#include <vector>
#include "Core/base.h"

namespace Core
{
    class VulkanValidator
    {
    public:
        VulkanValidator() = default;
        ~VulkanValidator() = default;

        void PopulateExtsAndLayers(std::vector<const char*>& outExtensions, std::vector<const char*>& outLayers);
        void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& createInfo,
                                              VkInstanceCreateInfo& instanceCreateInfo);

        void InitializeDebugMessenger(VkInstance instance);
        void ShutdownDebugMessenger(VkInstance instance);

        VulkanValidator(const VulkanValidator&) = delete;
        VulkanValidator& operator=(const VulkanValidator&) = delete;
        VulkanValidator(VulkanValidator&&) = delete;
        VulkanValidator& operator=(VulkanValidator&&) = delete;

    private:
        bool CheckValidationLayerSupport() const;

        VkDebugUtilsMessengerCreateInfoEXT GetDefaultMessengerCreateInfo() const;

        static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
                                                            VkDebugUtilsMessageTypeFlagsEXT messageType,
                                                            const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
                                                            void* pUserData);

    private:
        inline static std::vector<const char*> s_ValidationLayers = {"VK_LAYER_KHRONOS_validation"};
        VkDebugUtilsMessengerEXT m_DebugMessenger = VK_NULL_HANDLE;

#ifdef NDEBUG
        const bool m_EnableValidationLayers = false;
#else
        const bool m_EnableValidationLayers = true;
#endif
    };
}
