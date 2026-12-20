#include "pch.h"
#include "VulkanDevice.h"
#include "VulkanSwapChain.h"
#include <set>
#include <cmath>
#include <algorithm>

namespace Core
{
    void VulkanDevice::Init(VkInstance instance, VkSurfaceKHR surface)
    {
        m_Instance = instance;
        m_Surface = surface;
        PickPhysicalDevice();
        CreateLogicalDevice();
    }

    void VulkanDevice::Shutdown()
    {
        if(m_LogicalDevice == VK_NULL_HANDLE) return;
        m_SamplerAnisotropy = 1.0f;
        
        vkDestroyDevice(m_LogicalDevice, nullptr);
        m_LogicalDevice = VK_NULL_HANDLE;
        m_PhysicalDevice = VK_NULL_HANDLE;
        m_QueueFamilies = {};
        m_GraphicsQueue= VK_NULL_HANDLE;
        m_PresentQueue = VK_NULL_HANDLE;
    }

    VkFormat VulkanDevice::FindDepthFormat() const
    {
        ENGINE_CORE_ASSERT(m_PhysicalDevice != VK_NULL_HANDLE, "Depth format selection requires a physical device!");

        constexpr std::array<VkFormat, 3> candidates = {
            VK_FORMAT_D32_SFLOAT,
            VK_FORMAT_D32_SFLOAT_S8_UINT,
            VK_FORMAT_D24_UNORM_S8_UINT
        };

        constexpr VkFormatFeatureFlags requiredFeatures = VK_FORMAT_FEATURE_DEPTH_STENCIL_ATTACHMENT_BIT;

        for (VkFormat format : candidates)
        {
            VkFormatProperties properties{};
            vkGetPhysicalDeviceFormatProperties(m_PhysicalDevice, format, &properties);

            if ((properties.optimalTilingFeatures & requiredFeatures) == requiredFeatures)
                return format;
        }

        ENGINE_CORE_ASSERT(false, "Failed to find a supported depth attachment format!");
        std::abort();
    }

    VkSampleCountFlagBits VulkanDevice::FindSupportedSampleCount(VkFormat colorFormat, VkFormat depthFormat) const
    {
        ENGINE_CORE_ASSERT(m_PhysicalDevice != VK_NULL_HANDLE, "Sample-count selection requires a physical device!");

        VkPhysicalDeviceProperties deviceProperties{};
        vkGetPhysicalDeviceProperties(m_PhysicalDevice, &deviceProperties);

        VkImageFormatProperties colorProperties{};
        VkResult result = vkGetPhysicalDeviceImageFormatProperties(
            m_PhysicalDevice,
            colorFormat,
            VK_IMAGE_TYPE_2D,
            VK_IMAGE_TILING_OPTIMAL,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            0,
            &colorProperties);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Unsupported color attachment image format!");
        
        VkImageFormatProperties depthProperties{};
        result = vkGetPhysicalDeviceImageFormatProperties(
            m_PhysicalDevice,
            depthFormat,
            VK_IMAGE_TYPE_2D,
            VK_IMAGE_TILING_OPTIMAL,
            VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            0,
            &depthProperties);

        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Unsupported depth attachment image format!");
        
        const VkSampleCountFlags supported = 
            deviceProperties.limits.framebufferColorSampleCounts &
            deviceProperties.limits.framebufferDepthSampleCounts &
            colorProperties.sampleCounts &
            depthProperties.sampleCounts;

        constexpr std::array<VkSampleCountFlagBits, 3> candidates = {
            VK_SAMPLE_COUNT_4_BIT,
            VK_SAMPLE_COUNT_2_BIT,
            VK_SAMPLE_COUNT_1_BIT
        };

        for (const auto sampleCount : candidates)
        {
            if ((supported & sampleCount) != 0)
                return sampleCount;
        }

        ENGINE_CORE_ASSERT(false, "No compatible sample count!");
        std::abort();
    }

    QueueFamilyIndices VulkanDevice::FindQueueFamilies(VkPhysicalDevice device) const
    {
        uint32_t queueFamilyCount = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, nullptr);
        
        std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount);
        vkGetPhysicalDeviceQueueFamilyProperties(device, &queueFamilyCount, queueFamilies.data());

        QueueFamilyIndices indices;
        for (uint32_t i = 0; i < queueFamilyCount; i++)
        {
            const auto& family = queueFamilies[i];
            if (family.queueCount == 0)
                continue;

            const bool graphicsSupported = (family.queueFlags & VK_QUEUE_GRAPHICS_BIT) != 0;

            VkBool32 presentSupported = false;
            VkResult result = vkGetPhysicalDeviceSurfaceSupportKHR(device, i, m_Surface, &presentSupported);
            
            ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to query queue presentation support!");

            if (graphicsSupported && presentSupported)
            {
                indices.graphicsFamily = i;
                indices.presentFamily = i;
                break;
            }
            if (graphicsSupported && !indices.graphicsFamily)
                indices.graphicsFamily = i;

            if (presentSupported && !indices.presentFamily)
                indices.presentFamily = i;
        }
        return indices;
    }

    VkExtent2D VulkanDevice::FindRenderTargetExtentLimit(
        VkFormat colorFormat,
        VkFormat depthFormat,
        VkSampleCountFlagBits samples) const
    {
        ENGINE_CORE_ASSERT(m_PhysicalDevice != VK_NULL_HANDLE,
            "Render-target limits require a physical device!");

        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(m_PhysicalDevice, &properties);

        const auto& limits = properties.limits;

        ENGINE_CORE_ASSERT(
            (limits.framebufferColorSampleCounts & samples) != 0 &&
            (limits.framebufferDepthSampleCounts & samples) != 0,
            "Unsupported render-target sample count!");


        VkExtent2D extent{
            std::min({
                limits.maxImageDimension2D,
                limits.maxFramebufferWidth,
                limits.maxViewportDimensions[0]
            }),
            std::min({
                limits.maxImageDimension2D,
                limits.maxFramebufferHeight,
                limits.maxViewportDimensions[1]
            })
        };

        const double viewportUpperBound = std::floor(static_cast<double>(limits.viewportBoundsRange[1]));

        ENGINE_CORE_ASSERT(
            std::isfinite(viewportUpperBound) &&
            viewportUpperBound >= 1.0 &&
            limits.viewportBoundsRange[0] <= 0.0f,
            "Unsupported device viewport bounds!");

        extent.width = static_cast<uint32_t>(std::min(
            static_cast<double>(extent.width),
            viewportUpperBound));

        extent.height = static_cast<uint32_t>(std::min(
            static_cast<double>(extent.height),
            viewportUpperBound));

        const auto intersectImageLimit = [&](
            VkFormat format,
            VkImageUsageFlags usage,
            VkSampleCountFlagBits imageSamples)
        {
            VkImageFormatProperties imageProperties{};

            const VkResult result = vkGetPhysicalDeviceImageFormatProperties(
                m_PhysicalDevice,
                format,
                VK_IMAGE_TYPE_2D,
                VK_IMAGE_TILING_OPTIMAL,
                usage,
                0,
                &imageProperties);
            
            ENGINE_CORE_ASSERT(result == VK_SUCCESS,
                "Unsupported render-target format and usage!");

            ENGINE_CORE_ASSERT((imageProperties.sampleCounts & imageSamples) != 0,
                "Unsupported image sample count!");

            extent.width = std::min(
                extent.width,
                imageProperties.maxExtent.width);

            extent.height = std::min(
                extent.height,
                imageProperties.maxExtent.height);
        };
    
        intersectImageLimit(
            colorFormat,
            VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT |
                VK_IMAGE_USAGE_SAMPLED_BIT,
            VK_SAMPLE_COUNT_1_BIT);

        intersectImageLimit(
            depthFormat,
            VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            samples);

        
        if (samples != VK_SAMPLE_COUNT_1_BIT)
        {
            intersectImageLimit(
                colorFormat,
                VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
                samples);
        }

        ENGINE_CORE_ASSERT(extent.width > 0 && extent.height > 0,
            "Device reported an empty render-target limit!");

        return extent;
    }

    void VulkanDevice::PickPhysicalDevice()
    {
        uint32_t deviceCount = 0;
        vkEnumeratePhysicalDevices(m_Instance, &deviceCount, nullptr);

        if (deviceCount <= 0)
        {
            ENGINE_CORE_ASSERT(false, "Failed to find GPUs with Vulkan Support!");
        }

        std::vector<VkPhysicalDevice> devices(deviceCount);
        vkEnumeratePhysicalDevices(m_Instance, &deviceCount, devices.data());

        int bestScore = -1;
        for (const auto& device : devices) 
        {
            const auto indices = FindQueueFamilies(device);
            if (!IsDeviceSuitable(device, indices)) 
                continue;
            
            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(device, &properties);

            int score = 0;

            switch (properties.deviceType)
            {
            case VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU:
                score = 300;
                break;
            case VK_PHYSICAL_DEVICE_TYPE_INTEGRATED_GPU:
                score = 200;
                break;
            case VK_PHYSICAL_DEVICE_TYPE_VIRTUAL_GPU:
                score = 100;
                break;
            default:
                score = 0;
                break;
            }

            if (score > bestScore)
            {
                bestScore = score;
                m_PhysicalDevice = device;
                m_QueueFamilies = indices;
            }
        }

        if (m_PhysicalDevice == VK_NULL_HANDLE) 
        {
            ENGINE_CORE_ASSERT(false, "Failed to find a suitable GPU!");
        }
    }

    void VulkanDevice::CreateLogicalDevice()
    {
        const auto& indices = m_QueueFamilies;

        const float queuePriority = 1.0f;
        auto queueCreateInfos = ConfigureQueueCreateInfo(indices, queuePriority);
        
        VkDeviceCreateInfo createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
        createInfo.pQueueCreateInfos = queueCreateInfos.data();
        createInfo.queueCreateInfoCount = static_cast<uint32_t>(queueCreateInfos.size());

        VkPhysicalDeviceFeatures supportedFeatures{};
        vkGetPhysicalDeviceFeatures(m_PhysicalDevice, &supportedFeatures);

        VkPhysicalDeviceFeatures deviceFeatures{};
        m_SamplerAnisotropy = 1.0f;

        if (supportedFeatures.samplerAnisotropy)
        {
            deviceFeatures.samplerAnisotropy = VK_TRUE;

            VkPhysicalDeviceProperties properties{};
            vkGetPhysicalDeviceProperties(
                m_PhysicalDevice,
                &properties);

            const float requestedAnisostropy = 8.0f;

            m_SamplerAnisotropy = std::min(requestedAnisostropy, properties.limits.maxSamplerAnisotropy);
        }
        
        createInfo.pEnabledFeatures = &deviceFeatures;
        createInfo.enabledExtensionCount = static_cast<uint32_t>(m_DeviceExtensions.size());
        createInfo.ppEnabledExtensionNames = m_DeviceExtensions.data();
        createInfo.enabledLayerCount = 0;
        createInfo.ppEnabledLayerNames = nullptr;

        if (vkCreateDevice(m_PhysicalDevice, &createInfo, nullptr, &m_LogicalDevice) != VK_SUCCESS) 
        {
            ENGINE_CORE_ASSERT(false, "failed to create logical device!");
        }
        volkLoadDevice(m_LogicalDevice);
        
        vkGetDeviceQueue(m_LogicalDevice, indices.graphicsFamily.value(), 0, &m_GraphicsQueue);
        vkGetDeviceQueue(m_LogicalDevice, indices.presentFamily.value(), 0, &m_PresentQueue);
    }

    bool VulkanDevice::IsDeviceSuitable(VkPhysicalDevice device, const QueueFamilyIndices& indices)
    {
        if (!indices.IsComplete())
            return false;

        if (indices.graphicsFamily != indices.presentFamily)
            return false;

        if (!CheckDeviceExtensionSupport(device))
            return false;
        
        const auto support = VulkanSwapChain::QuerySwapChainSupport(device, m_Surface);

        return !support.formats.empty() && !support.presentModes.empty();
    }

    bool VulkanDevice::CheckDeviceExtensionSupport(VkPhysicalDevice device)
    {
        uint32_t extensionCount;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);

        std::vector<VkExtensionProperties> availableExtensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, availableExtensions.data());

        std::set<std::string> requiredExtensions(m_DeviceExtensions.begin(), m_DeviceExtensions.end());

        for (const auto& extension : availableExtensions) 
        {
            requiredExtensions.erase(extension.extensionName);
        }

        return requiredExtensions.empty();
    }

    std::vector<VkDeviceQueueCreateInfo> VulkanDevice::ConfigureQueueCreateInfo(QueueFamilyIndices indices, const float& queuePriority)
    {
        std::vector<VkDeviceQueueCreateInfo> queueCreateInfos{};

        std::set<uint32_t> uniqueQueueFamilies = 
        { 
            indices.graphicsFamily.value(), 
            indices.presentFamily.value() 
        };
        
        for (uint32_t queueFamily : uniqueQueueFamilies) {
            VkDeviceQueueCreateInfo queueCreateInfo{};
            queueCreateInfo.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            queueCreateInfo.queueFamilyIndex = queueFamily;
            queueCreateInfo.queueCount = 1;
            queueCreateInfo.pQueuePriorities = &queuePriority;
            queueCreateInfos.push_back(queueCreateInfo);
        }

        return queueCreateInfos;
    }
}