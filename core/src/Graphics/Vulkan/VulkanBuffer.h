#pragma once
#include <cstdint>
#include <volk.h>

namespace Core
{
    class VulkanBuffer
    {
    public:
        VulkanBuffer(VkDevice device,
                     VkPhysicalDevice physicalDevice,
                     VkDeviceSize size,
                     VkBufferUsageFlags usage,
                     VkMemoryPropertyFlags memoryProperties);
        ~VulkanBuffer();

        void Upload(const void* data, VkDeviceSize size, VkDeviceSize offset = 0);

        VkBuffer GetHandle() const { return m_Buffer; }
        VkDeviceSize GetSize() const { return m_Size; }

        VulkanBuffer(const VulkanBuffer&) = delete;
        VulkanBuffer& operator=(const VulkanBuffer&) = delete;

    private:
        VkDevice m_Device = VK_NULL_HANDLE;

        VkBuffer m_Buffer = VK_NULL_HANDLE;
        VkDeviceMemory m_Memory = VK_NULL_HANDLE;

        VkDeviceSize m_Size = 0;
        VkMemoryPropertyFlags m_MemoryProperties = 0;
    };
}
