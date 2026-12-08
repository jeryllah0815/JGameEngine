#include "pch.h"
#include "VulkanBuffer.h"
#include "Core/base.h"

namespace Core
{
    VulkanBuffer::VulkanBuffer(VkDevice device, VkPhysicalDevice physicalDevice, VkDeviceSize size, VkBufferUsageFlags usage, VkMemoryPropertyFlags memoryProperties)
    : m_Device(device)
    , m_Size(size)
    , m_MemoryProperties(memoryProperties)
    {
        VkBufferCreateInfo bufferInfo{};
        bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
        bufferInfo.size = m_Size;
        bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
        bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

        VkResult result = vkCreateBuffer(m_Device, &bufferInfo, nullptr, &m_Buffer);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create vkBuffer!");

        VkMemoryRequirements requirements;
        vkGetBufferMemoryRequirements(m_Device, m_Buffer, &requirements);

        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = requirements.size;
        allocInfo.memoryTypeIndex = FindMemoryType(physicalDevice, requirements.memoryTypeBits, memoryProperties);

        result = vkAllocateMemory(m_Device, &allocInfo, nullptr, &m_Memory);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to allocate buffer memory!");
        
        result = vkBindBufferMemory(m_Device, m_Buffer, m_Memory, 0);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to bind buffer memory!");
    }

    VulkanBuffer::~VulkanBuffer()
    {
        if(m_Buffer != VK_NULL_HANDLE)
            vkDestroyBuffer(m_Device, m_Buffer, nullptr);
        if(m_Memory != VK_NULL_HANDLE)
            vkFreeMemory(m_Device, m_Memory, nullptr);
    }
 
    void VulkanBuffer::Upload(const void* data, VkDeviceSize size, VkDeviceSize offset)
    {
        const VkMemoryPropertyFlags requiredProperties = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
        ENGINE_CORE_ASSERT((m_MemoryProperties & requiredProperties) == requiredProperties, "Upload requires host-visible, host-coherent memory!");
        
        ENGINE_CORE_ASSERT(offset <= m_Size, "Buffer upload offset is out of bounds!");
        ENGINE_CORE_ASSERT(size <= size - offset, "Buffer upload exceeds buffer size!");
        
        if (size == 0) return;

        ENGINE_CORE_ASSERT(data != nullptr, "Buffer upload data must not be null");

        void* mappedMemory = nullptr;

        const VkResult result = vkMapMemory(m_Device, m_Memory, 0, VK_WHOLE_SIZE, 0, &mappedMemory);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to map buffer memory!");
        auto* destination = static_cast<unsigned char*>(mappedMemory);

        std::memcpy(destination + static_cast<std::size_t>(offset), data, static_cast<std::size_t>(size));
        vkUnmapMemory(m_Device, m_Memory);
    }

    uint32_t VulkanBuffer::FindMemoryType(VkPhysicalDevice physicalDevice, uint32_t typeFilter, VkMemoryPropertyFlags properties)
    {
        VkPhysicalDeviceMemoryProperties memProperties{};
        vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

        for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
        {
            const bool compatibleType = (typeFilter & (1 << i)) != 0;

            const bool hasRequiredProperties = (memProperties.memoryTypes[i].propertyFlags & properties) == properties;

            if (compatibleType && hasRequiredProperties)
                return i;

        }

        ENGINE_CORE_ASSERT(false, "failed to find suitable memory type");
        std::abort();
    }
}