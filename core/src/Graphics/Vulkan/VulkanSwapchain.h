#pragma once

#include <span>
#include <vector>

#include <volk.h>

#include "Core/base.h"
#include "VulkanDevice.h"
#include "VulkanStructs.h"

namespace Core
{
    class Window;

    class VulkanSwapchain
    {
    public:
        VulkanSwapchain() = default;
        ~VulkanSwapchain();

        void Init(VulkanDevice& device,
                  VkSurfaceKHR surface,
                  const SwapchainSupportDetails& swapchainSupport,
                  VkExtent2D);

        void Shutdown();

        static SwapchainSupportDetails QuerySwapchainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);
        static VkExtent2D ChooseSwapExtent(Window& window, const VkSurfaceCapabilitiesKHR& capabilities);

        VkResult AcquireNextImage(VkSemaphore imageAvailable, uint32_t& imageIndex) const;
        VkResult Present(VkQueue presentQueue, uint32_t imageIndex) const;

        VkSemaphore GetRenderFinishedSemaphore(uint32_t imageIndex) const
        {
            return m_RenderFinishedSemaphores[imageIndex];
        }
        VkExtent2D GetExtent() const { return m_SwapchainExtent; }
        VkFormat GetFormat() const { return m_SwapchainImageFormat; }
        uint32_t GetMinImageCount() const { return m_MinImageCount; }
        std::span<const VkImageView> GetImageViews() const { return m_SwapchainImageViews; }
        VkSwapchainKHR GetHandle() const { return m_Swapchain; }

        VulkanSwapchain(const VulkanSwapchain&) = delete;
        VulkanSwapchain& operator=(const VulkanSwapchain&) = delete;
        VulkanSwapchain(VulkanSwapchain&&) = delete;
        VulkanSwapchain& operator=(VulkanSwapchain&&) = delete;

    private:
        void CreateImageViews();

        VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availFormats);
        VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availPresentModes);
        uint32_t ComputeImageCount(const VkSurfaceCapabilitiesKHR& capabilities);

    private:
        VulkanDevice* m_DeviceRef = nullptr;

        VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
        std::vector<VkImage> m_SwapchainImages;
        std::vector<VkImageView> m_SwapchainImageViews;
        std::vector<VkSemaphore> m_RenderFinishedSemaphores;

        VkFormat m_SwapchainImageFormat = VK_FORMAT_UNDEFINED;
        VkExtent2D m_SwapchainExtent = {0, 0};
        uint32_t m_MinImageCount = 0;
    };
}
