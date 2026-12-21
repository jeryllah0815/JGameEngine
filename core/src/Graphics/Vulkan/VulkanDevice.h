#pragma once

#include <vector>
#include <volk.h>

#include "Core/base.h"

#include "VulkanStructs.h"

namespace Core
{
    class VulkanDevice
    {
    public:
        VulkanDevice() = default;
        ~VulkanDevice() = default;

        void Init(VkInstance instance, VkSurfaceKHR surface);
        void Shutdown();

        VkFormat FindDepthFormat() const;
        VkSampleCountFlagBits FindSupportedSampleCount(VkFormat colorFormat, VkFormat depthFormat) const;
        VkExtent2D FindRenderTargetExtentLimit(VkFormat colorFormat,
                                               VkFormat depthFormat,
                                               VkSampleCountFlagBits samples) const;

        VkPhysicalDevice GetPhysicalDevice() const { return m_PhysicalDevice; }
        VkDevice GetLogicalDevice() const { return m_LogicalDevice; }
        VkQueue GetGraphicsQueue() const { return m_GraphicsQueue; }
        VkQueue GetPresentQueue() const { return m_PresentQueue; }
        float GetSamplerAnisotropy() const { return m_SamplerAnisotropy; }
        const QueueFamilyIndices& GetQueueFamilies() const { return m_QueueFamilies; }

        VulkanDevice(const VulkanDevice&) = delete;
        VulkanDevice& operator=(const VulkanDevice&) = delete;
        VulkanDevice(VulkanDevice&&) = delete;
        VulkanDevice& operator=(VulkanDevice&&) = delete;

    private:
        void PickPhysicalDevice();
        void CreateLogicalDevice();
        QueueFamilyIndices FindQueueFamilies(VkPhysicalDevice device) const;
        bool IsDeviceSuitable(VkPhysicalDevice device, const QueueFamilyIndices& indices);
        bool CheckDeviceExtensionSupport(VkPhysicalDevice device);

        std::vector<VkDeviceQueueCreateInfo> ConfigureQueueCreateInfo(QueueFamilyIndices indices,
                                                                      const float& queuePriority);

    private:
        VkInstance m_Instance = VK_NULL_HANDLE;
        VkSurfaceKHR m_Surface = VK_NULL_HANDLE;
        VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
        QueueFamilyIndices m_QueueFamilies{};

        VkDevice m_LogicalDevice = VK_NULL_HANDLE;
        VkQueue m_GraphicsQueue = VK_NULL_HANDLE;
        VkQueue m_PresentQueue = VK_NULL_HANDLE;

        const std::vector<const char*> m_DeviceExtensions = {VK_KHR_SWAPCHAIN_EXTENSION_NAME};

        float m_SamplerAnisotropy = 1.0f;
    };
}
