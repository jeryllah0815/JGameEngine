#pragma once

#include <volk.h>

namespace Core
{
    class VulkanSwapchainRenderPass
    {
    public:
        VulkanSwapchainRenderPass() = default;
        ~VulkanSwapchainRenderPass();

        void Init(VkDevice device, VkFormat colorFormat);
        void Shutdown();

        VkRenderPass GetHandle() const { return m_RenderPass; }

        VulkanSwapchainRenderPass(const VulkanSwapchainRenderPass&) = delete;
        VulkanSwapchainRenderPass& operator=(const VulkanSwapchainRenderPass&) = delete;
        VulkanSwapchainRenderPass(VulkanSwapchainRenderPass&&) = delete;
        VulkanSwapchainRenderPass& operator=(VulkanSwapchainRenderPass&&) = delete;

    private:
        VkDevice m_Device = VK_NULL_HANDLE;
        VkRenderPass m_RenderPass = VK_NULL_HANDLE;
    };
}
