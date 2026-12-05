#include "VulkanFrameResource.h"

namespace Core
{
    VulkanFrameResource::VulkanFrameResource(VkDevice device, uint32_t graphicsQueueFamily)
    : m_Device(device)
    {
        m_CommandBuffer = CreateUnique<VulkanCommandBuffer>(device, graphicsQueueFamily);
        ENGINE_LOG_INFO("CommandPool and Buffer Created!");
        
        CreateSyncObjects();
    }

    VulkanFrameResource::~VulkanFrameResource()
    {
        DestroySyncObjects();
        m_CommandBuffer.reset();
    }

    void VulkanFrameResource::WaitUntilAvailable() const
    {

    }

    void VulkanFrameResource::ResetFence()
    {

    }

    void VulkanFrameResource::CreateSyncObjects()
    {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkResult res = vkCreateSemaphore(m_Device, &semaphoreInfo, nullptr, &m_imageAvailableSemaphore);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to create Image-available Semaphore!");

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;

        res = vkCreateFence(m_Device, &fenceInfo, nullptr, &m_FrameFence);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to create Frame Fence!");

        ENGINE_LOG_INFO("VulkanFrameResource: Frame Sync Object Created!");
    }

    void VulkanFrameResource::DestroySyncObjects()
    {
        if (m_imageAvailableSemaphore != VK_NULL_HANDLE)
        {
            vkDestroySemaphore(m_Device, m_imageAvailableSemaphore, nullptr);
            m_imageAvailableSemaphore = VK_NULL_HANDLE;
        }

        if (m_FrameFence != VK_NULL_HANDLE)
        {
            vkDestroyFence(m_Device, m_FrameFence, nullptr);
            m_FrameFence = VK_NULL_HANDLE;
        }
    }
}