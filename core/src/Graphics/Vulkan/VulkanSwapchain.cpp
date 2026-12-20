#include "pch.h"
#include "VulkanSwapchain.h"

#include <limits>
#include <algorithm>
#include <cstdlib>
#include <initializer_list>

#include <SDL3/SDL.h>

#include "VulkanUtility.h"
#include "Core/Window.h"

namespace Core
{
    namespace 
    {
        VkCompositeAlphaFlagBitsKHR ChooseCompositeAlpha(
            VkCompositeAlphaFlagsKHR supported)
        {
            for (const auto mode : {
                VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
                VK_COMPOSITE_ALPHA_PRE_MULTIPLIED_BIT_KHR,
                VK_COMPOSITE_ALPHA_POST_MULTIPLIED_BIT_KHR,
                VK_COMPOSITE_ALPHA_INHERIT_BIT_KHR
            })
            {
                if ((supported & mode) != 0)
                    return mode;

            }
            ENGINE_CORE_ASSERT(false, "No supported composite alpha mode!");
            std::abort();
        }
    }

    VulkanSwapchain::~VulkanSwapchain()
    {
        Shutdown();
    }

    void VulkanSwapchain::Shutdown()
    {
        if (!m_DeviceRef || m_DeviceRef->GetLogicalDevice() == VK_NULL_HANDLE)
            return;

        VkDevice device = m_DeviceRef->GetLogicalDevice();

        for (VkSemaphore semaphore : m_RenderFinishedSemaphores)
            vkDestroySemaphore(device, semaphore, nullptr);
        m_RenderFinishedSemaphores.clear();

        for (VkImageView imageView : m_SwapchainImageViews)
            vkDestroyImageView(device, imageView, nullptr);
        m_SwapchainImageViews.clear();

        // Safely destroy root swapchain mapping allocation
        if (m_Swapchain != VK_NULL_HANDLE)
        {
            vkDestroySwapchainKHR(device, m_Swapchain, nullptr);
            m_Swapchain = VK_NULL_HANDLE;
        }
        
        m_SwapchainImages.clear();
        m_SwapchainImageFormat = VK_FORMAT_UNDEFINED;
        m_SwapchainExtent = {0, 0};
        m_MinImageCount = 0;

        m_DeviceRef = nullptr;
    }
    
    void VulkanSwapchain::Init(
        VulkanDevice& device, 
        VkSurfaceKHR surface, 
        const SwapchainSupportDetails& swapchainSupport,
        VkExtent2D extent)
    {
        ENGINE_CORE_ASSERT(
        m_Swapchain == VK_NULL_HANDLE,
        "Shutdown the existing swapchain before initializing!");

        ENGINE_CORE_ASSERT(
            device.GetLogicalDevice() != VK_NULL_HANDLE,
            "Swapchain requires an initialized device!");

        ENGINE_CORE_ASSERT(
            extent.width > 0 && extent.height > 0,
            "Swapchain requires a positive extent!");

        ENGINE_CORE_ASSERT(
            surface != VK_NULL_HANDLE,
            "Swapchain requires a valid surface!");

        ENGINE_CORE_ASSERT(
            !swapchainSupport.formats.empty(),
            "No supported swapchain surface formats!");

        ENGINE_CORE_ASSERT(
            !swapchainSupport.presentModes.empty(),
            "No supported swapchain presentation modes!");

        m_DeviceRef = &device;
        
        const VkDevice logicalDevice = m_DeviceRef->GetLogicalDevice();

        VkSurfaceFormatKHR surfaceFormat = ChooseSwapSurfaceFormat(swapchainSupport.formats);
        VkPresentModeKHR presentMode = ChooseSwapPresentMode(swapchainSupport.presentModes);
        uint32_t minImageCount = ComputeImageCount(swapchainSupport.capabilities);

        VkSwapchainCreateInfoKHR createInfo{};
        createInfo.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        createInfo.surface = surface;

        createInfo.minImageCount = minImageCount;
        createInfo.imageFormat = surfaceFormat.format;
        createInfo.imageColorSpace = surfaceFormat.colorSpace;
        createInfo.imageExtent = extent;
        createInfo.imageArrayLayers = 1;
        createInfo.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

        const auto& indices = m_DeviceRef->GetQueueFamilies();
        uint32_t queueFamilyIndices[] = {indices.graphicsFamily.value(), indices.presentFamily.value()};

        if (indices.graphicsFamily != indices.presentFamily) 
        {
            createInfo.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            createInfo.queueFamilyIndexCount = 2;
            createInfo.pQueueFamilyIndices = queueFamilyIndices;
        } 
        else 
        {
            createInfo.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            createInfo.queueFamilyIndexCount = 0; 
            createInfo.pQueueFamilyIndices = nullptr; 
        }

        createInfo.preTransform = swapchainSupport.capabilities.currentTransform;
        createInfo.compositeAlpha = ChooseCompositeAlpha(swapchainSupport.capabilities.supportedCompositeAlpha);
        createInfo.presentMode = presentMode;
        createInfo.clipped = VK_TRUE;
        createInfo.oldSwapchain = VK_NULL_HANDLE;

        if (vkCreateSwapchainKHR(logicalDevice, &createInfo, nullptr, &m_Swapchain) != VK_SUCCESS) 
            ENGINE_CORE_ASSERT(false, "Failed to create swap chain!");

        m_SwapchainImageFormat = surfaceFormat.format;
        m_SwapchainExtent = extent;
        m_MinImageCount = swapchainSupport.capabilities.minImageCount;

        m_SwapchainImages = Vulkan::Utility::Enumerate<VkImage>(
            vkGetSwapchainImagesKHR,
            logicalDevice,
            m_Swapchain);
        ENGINE_CORE_ASSERT(!m_SwapchainImages.empty(),
            "Swapchain returned no images!");

        CreateImageViews();

        m_RenderFinishedSemaphores.resize(m_SwapchainImages.size(), VK_NULL_HANDLE);
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        for (auto& semaphore : m_RenderFinishedSemaphores)
        {
            const VkResult res = vkCreateSemaphore(logicalDevice, &semaphoreInfo, nullptr, &semaphore);

            ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to create render-finished semaphore");
        }
    }

    
    VkResult VulkanSwapchain::AcquireNextImage(VkSemaphore imageAvailable, uint32_t& imageIndex) const
    {
        return vkAcquireNextImageKHR(m_DeviceRef->GetLogicalDevice(), m_Swapchain, std::numeric_limits<uint64_t>::max(), imageAvailable, VK_NULL_HANDLE, &imageIndex);
    }

    VkResult VulkanSwapchain::Present(VkQueue presentQueue, uint32_t imageIndex) const
    {
        const VkSemaphore renderFinished = m_RenderFinishedSemaphores.at(imageIndex);

        VkPresentInfoKHR presentInfo{};

        presentInfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
        presentInfo.waitSemaphoreCount = 1;
        presentInfo.pWaitSemaphores = &renderFinished;
        presentInfo.swapchainCount = 1;
        presentInfo.pSwapchains = &m_Swapchain;
        presentInfo.pImageIndices = &imageIndex;

        return vkQueuePresentKHR(presentQueue, &presentInfo);
    }

    VkSurfaceFormatKHR VulkanSwapchain::ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availFormats)
    {
        for (const auto& availFormat : availFormats)
        {
            if (availFormat.format == VK_FORMAT_B8G8R8A8_SRGB &&
                availFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
                return availFormat;
        }

        return availFormats[0];
    }

    VkPresentModeKHR VulkanSwapchain::ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availPresentModes)
    {
        for (const auto& availPresentMode : availPresentModes)
        {
            if (availPresentMode == VK_PRESENT_MODE_MAILBOX_KHR)
                return availPresentMode;
        }
        return VK_PRESENT_MODE_FIFO_KHR;
    }
    
    VkExtent2D VulkanSwapchain::ChooseSwapExtent(Window& window, const VkSurfaceCapabilitiesKHR& capabilities)
    {
        int width = 0;
        int height = 0;

        const bool gotSize = SDL_GetWindowSizeInPixels(
            window.GetSDLWindow(),
            &width,
            &height);

        ENGINE_CORE_ASSERT(gotSize,
            "Failed to query window pixel size!");
        
        if (width <= 0 || height <= 0)
            return {};

        if (capabilities.maxImageExtent.width == 0 ||
        capabilities.maxImageExtent.height == 0)
        {
            return {};
        }

        if (capabilities.currentExtent.width !=
            std::numeric_limits<uint32_t>::max())
        {
            return capabilities.currentExtent;
        }

        return {
            std::clamp(
                static_cast<uint32_t>(width),
                capabilities.minImageExtent.width,
                capabilities.maxImageExtent.width),

            std::clamp(
                static_cast<uint32_t>(height),
                capabilities.minImageExtent.height,
                capabilities.maxImageExtent.height)
        };
    }

    uint32_t VulkanSwapchain::ComputeImageCount(const VkSurfaceCapabilitiesKHR& capabilities)
    {
        uint32_t imageCount = capabilities.minImageCount + 1;
        
        // maxImageCount = 0 means there is no upper frame budget restriction from the OS driver
        if (capabilities.maxImageCount > 0 && imageCount > capabilities.maxImageCount)
        {
            imageCount = capabilities.maxImageCount;
        }
        return imageCount;
    }

    void VulkanSwapchain::CreateImageViews()
    {
        VkDevice logicalDevice = m_DeviceRef->GetLogicalDevice();
        m_SwapchainImageViews.resize(m_SwapchainImages.size());

        for (size_t i = 0; i < m_SwapchainImages.size(); i++) 
        {
            VkImageViewCreateInfo createInfo{};
            createInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            createInfo.image = m_SwapchainImages[i];

            createInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
            createInfo.format = m_SwapchainImageFormat;

            createInfo.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            createInfo.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;
            
            createInfo.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            createInfo.subresourceRange.baseMipLevel = 0;
            createInfo.subresourceRange.levelCount = 1;
            createInfo.subresourceRange.baseArrayLayer = 0;
            createInfo.subresourceRange.layerCount = 1;
            
            if (vkCreateImageView(logicalDevice, &createInfo, nullptr, &m_SwapchainImageViews[i]) != VK_SUCCESS) 
            {
                ENGINE_CORE_ASSERT(false, "Failed to create image views!");
            }
        }
    }

    SwapchainSupportDetails VulkanSwapchain::QuerySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface)
    {
        SwapchainSupportDetails details;

        const VkResult result = 
            vkGetPhysicalDeviceSurfaceCapabilitiesKHR(
                device, 
                surface, 
                &details.capabilities);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to query surface capabilities");

        details.formats = 
            Vulkan::Utility::Enumerate<VkSurfaceFormatKHR>(
                vkGetPhysicalDeviceSurfaceFormatsKHR,
                device,
                surface);

        details.presentModes = 
            Vulkan::Utility::Enumerate<VkPresentModeKHR>(
                vkGetPhysicalDeviceSurfacePresentModesKHR,
                device,
                surface);

        return details;
    }
}