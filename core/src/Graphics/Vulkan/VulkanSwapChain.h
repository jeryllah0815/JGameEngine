#pragma once
#include "Core/base.h"
#include "Core/Window.h"
#include "VulkanDevice.h"
#include "VulkanStructs.h"
#include <volk.h>
#include <vector>

namespace Core
{
    
    class VulkanSwapChain
    {
    public:
        VulkanSwapChain() = default;
        ~VulkanSwapChain();

        void Init(Window* window, VulkanDevice& device, VkSurfaceKHR surface);
        void Shutdown();
        
        static SwapChainSupportDetails QuerySwapChainSupport(VkPhysicalDevice device, VkSurfaceKHR surface);

        VkResult AcquireNextImage(VkSemaphore imageAvailable, uint32_t& imageIndex) const;
        VkResult Present(VkQueue presentQueue, uint32_t imageIndex) const;

        VkSemaphore GetRenderFinishedSemaphore(uint32_t imageIndex) const { return m_RenderFinishedSemaphores[imageIndex]; }
        VkExtent2D GetExtent() const { return m_SwapchainExtent; }
        VkFormat GetFormat() const { return m_SwapchainImageFormat; }
        std::vector<VkImage> GetImages() const { return m_SwapchainImages; }
        std::vector<VkImageView>& GetImageViews() { return m_SwapchainImageViews; }
        VkSwapchainKHR GetHandle() const { return m_Swapchain; }

        VulkanSwapChain(const VulkanSwapChain&) = delete;
        VulkanSwapChain& operator=(const VulkanSwapChain&) = delete;
        VulkanSwapChain(VulkanSwapChain&&) = delete;
        VulkanSwapChain& operator=(VulkanSwapChain&&) = delete;
    private:
        VkSurfaceFormatKHR ChooseSwapSurfaceFormat(const std::vector<VkSurfaceFormatKHR>& availFormats);
        VkPresentModeKHR ChooseSwapPresentMode(const std::vector<VkPresentModeKHR>& availPresentModes);
        VkExtent2D ChooseSwapExtent(const VkSurfaceCapabilitiesKHR& capabilities);
        uint32_t ComputeImageCount(const VkSurfaceCapabilitiesKHR& capabilities);
        
        void CreateImageViews();
    private:    
        VulkanDevice* m_DeviceRef = nullptr;
        VkSwapchainKHR m_Swapchain = VK_NULL_HANDLE;
        Window* m_Window = nullptr;

        std::vector<VkImage> m_SwapchainImages;
        std::vector<VkImageView> m_SwapchainImageViews;
        std::vector<VkSemaphore> m_RenderFinishedSemaphores;

        VkFormat m_SwapchainImageFormat = VK_FORMAT_UNDEFINED;
        VkExtent2D m_SwapchainExtent = {0, 0};
    };
}