#pragma once
#include <cstdint>
#include <volk.h>

namespace Core
{
    class VulkanBuffer
    {
    public:
        VulkanBuffer(VkDevice device, VkPhysicalDevice physicalDevice, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags memoryProperties);
        ~VulkanBuffer();
        
        VulkanBuffer(const VulkanBuffer&) = delete;
        VulkanBuffer& operator=(const VulkanBuffer&) = delete;
        
        void Upload(const void* data, VkDeviceSize size, VkDeviceSize offset = 0);

        VkBuffer GetHandle() const { return m_Buffer; }
        VkDeviceSize GetSize() const { return m_Size; }
    private:
        uint32_t FindMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties);
    private:
        VkBuffer m_Buffer = VK_NULL_HANDLE;
        VkDeviceMemory m_Memory = VK_NULL_HANDLE;
        VkDeviceSize m_Size = 0;
        VkMemoryPropertyFlags m_MemoryProperties = 0;

        VkDevice m_Device = VK_NULL_HANDLE;  
    };
}