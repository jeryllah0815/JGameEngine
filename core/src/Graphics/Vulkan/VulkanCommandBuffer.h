#pragma once

#include <cstdint>
#include <volk.h>

namespace Core
{
    class VulkanCommandBuffer
    {
    public:
        VulkanCommandBuffer(VkDevice device, uint32_t queueFamilyIndex);
        ~VulkanCommandBuffer();

        void RecordCommandBuffer();
        
        VkCommandBuffer GetHandle() const { return m_CommandBuffer; }
        //Prevent copying
        VulkanCommandBuffer(const VulkanCommandBuffer&) = delete;
        VulkanCommandBuffer& operator=(const VulkanCommandBuffer&) = delete;
    private:
        VkDevice m_Device = VK_NULL_HANDLE;
        VkCommandPool m_CommandPool = VK_NULL_HANDLE;
        VkCommandBuffer m_CommandBuffer = VK_NULL_HANDLE;
    };
}