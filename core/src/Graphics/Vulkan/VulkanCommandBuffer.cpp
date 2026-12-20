#include "pch.h"
#include "VulkanCommandBuffer.h"
#include "Debug/Assert.h"

namespace Core
{
    VulkanCommandBuffer::VulkanCommandBuffer(VkDevice device, uint32_t queueFamilyIndex)
        : m_Device(device)
    {
        VkCommandPoolCreateInfo poolInfo{};
        poolInfo.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        poolInfo.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        poolInfo.queueFamilyIndex = queueFamilyIndex;

        if (vkCreateCommandPool(m_Device, &poolInfo, nullptr, &m_CommandPool))
            ENGINE_CORE_ASSERT(false, "Failed to create Command Pool!");

        VkCommandBufferAllocateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        bufferInfo.commandPool = m_CommandPool;
        bufferInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        bufferInfo.commandBufferCount = 1;

        if (vkAllocateCommandBuffers(m_Device, &bufferInfo, &m_CommandBuffer))
        {
            vkDestroyCommandPool(m_Device, m_CommandPool, nullptr);
            m_CommandPool = VK_NULL_HANDLE;
            ENGINE_CORE_ASSERT(false, "Failed to create Command Buffer!");
        }
    }

    VulkanCommandBuffer::~VulkanCommandBuffer()
    {
        if (m_CommandPool != VK_NULL_HANDLE)
        {
            vkDestroyCommandPool(m_Device, m_CommandPool, nullptr);
        }
    }
}
