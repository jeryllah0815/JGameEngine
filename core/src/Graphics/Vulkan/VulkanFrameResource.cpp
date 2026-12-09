#include "VulkanFrameResource.h"

namespace Core
{
    VulkanFrameResource::VulkanFrameResource(VkDevice device, VkPhysicalDevice physicalDevice, uint32_t graphicsQueueFamily)
    : m_Device(device)
    {
        m_CommandBuffer = CreateUnique<VulkanCommandBuffer>(device, graphicsQueueFamily);
        ENGINE_LOG_INFO("CommandPool and Buffer Created!");
        
        CreateSyncObjects();

        m_UniformBuffer = CreateUnique<VulkanBuffer>(
            device,
            physicalDevice,
            sizeof(UniformBufferObject),
            VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT
        );
    }

    VulkanFrameResource::~VulkanFrameResource()
    {
        m_UniformBuffer.reset();
        DestroySyncObjects();
        m_CommandBuffer.reset();
    }

    void VulkanFrameResource::WaitUntilAvailable() const
    {
        VkResult res = vkWaitForFences(m_Device, 1, &m_FrameFence, VK_TRUE, UINT64_MAX);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to wait for frame fence!");
    }

    void VulkanFrameResource::ResetFence()
    {
        VkResult res = vkResetFences(m_Device, 1, &m_FrameFence);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to reset frame fence!");
    }

    void VulkanFrameResource::UpdateUniformBuffer(const UniformBufferObject& data)
    {
        m_UniformBuffer->Upload(&data, sizeof(data));
    }

    void VulkanFrameResource::CreateSyncObjects()
    {
        VkSemaphoreCreateInfo semaphoreInfo{};
        semaphoreInfo.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkResult res = vkCreateSemaphore(m_Device, &semaphoreInfo, nullptr, &m_imageAvailableSemaphore);

        ENGINE_CORE_ASSERT(res == VK_SUCCESS, "Failed to create Image-available Semaphore!");

        VkFenceCreateInfo fenceInfo{};
        fenceInfo.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        fenceInfo.flags = VK_FENCE_CREATE_SIGNALED_BIT;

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