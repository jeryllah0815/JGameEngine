#pragma once
#include "Core/base.h"
#include <volk.h>

namespace Core
{
    struct QueueFamilyIndices 
    {
        std::optional<uint32_t> graphicsFamily;
        bool IsComplete() { return graphicsFamily.has_value(); }
    };

    class VulkanDevice
    {
    public:
        VulkanDevice() = default;
        ~VulkanDevice() = default;

        void Init(VkInstance instance);
        void Shutdown();
    private:
        void PickPhysicalDevice();
        void CreateLogicalDevice();
        bool IsDeviceSuitable(VkPhysicalDevice device);
        QueueFamilyIndices FindQueueFamilies(VkPhysicalDevice device);
    private:
        VkInstance m_Instance;
        VkPhysicalDevice m_PhysicalDevice = VK_NULL_HANDLE;
        VkDevice m_Device = VK_NULL_HANDLE;
        VkQueue m_Queue = VK_NULL_HANDLE;
    };
}