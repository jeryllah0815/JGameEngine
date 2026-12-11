#include "pch.h"
#include "VulkanImage.h"

#include <cstdlib>
#include "Core/base.h"
#include "VulkanUtility.h"

namespace Core
{
    VulkanImage::VulkanImage(
        VkDevice device,
        VkPhysicalDevice physicalDevice,
        uint32_t width, 
        uint32_t height,
        VkFormat format,
        VkImageUsageFlags usage,
        VkImageAspectFlags aspect)
    : m_Device(device)
    , m_Width(width)
    , m_Height(height)
    , m_Format(format)
    {
        ENGINE_CORE_ASSERT(device != VK_NULL_HANDLE && physicalDevice != VK_NULL_HANDLE, "Image creation requires valid devices!");
        ENGINE_CORE_ASSERT(width > 0 && height > 0, "Image dimensions must be greater than zero!");
    
        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.extent = {m_Width, m_Height, 1};
        imageInfo.mipLevels = 1;
        imageInfo.arrayLayers = 1;
        imageInfo.format = m_Format;
        imageInfo.tiling = VK_IMAGE_TILING_OPTIMAL;
        imageInfo.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        imageInfo.usage = usage;
        imageInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
        imageInfo.samples = VK_SAMPLE_COUNT_1_BIT;
        imageInfo.flags = 0;

        VkResult result = vkCreateImage(m_Device, &imageInfo, nullptr, &m_Image);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create vulkan image!");

        VkMemoryRequirements requirements;
        vkGetImageMemoryRequirements(m_Device, m_Image, &requirements);
        
        VkMemoryAllocateInfo allocInfo{};
        allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        allocInfo.allocationSize = requirements.size;
        allocInfo.memoryTypeIndex = Vulkan::Utility::FindMemoryType(physicalDevice, requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    
        result = vkAllocateMemory(m_Device, &allocInfo, nullptr, &m_Memory);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to allocate image memory!");

        result = vkBindImageMemory(m_Device, m_Image, m_Memory, 0);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to bind image memory!");

        VkImageViewCreateInfo viewInfo{};
        viewInfo.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        viewInfo.image = m_Image;
        viewInfo.viewType = VK_IMAGE_VIEW_TYPE_2D;
        viewInfo.format = m_Format;
        viewInfo.subresourceRange.aspectMask = aspect;
        viewInfo.subresourceRange.baseMipLevel = 0;
        viewInfo.subresourceRange.levelCount = 1;
        viewInfo.subresourceRange.baseArrayLayer = 0;
        viewInfo.subresourceRange.layerCount = 1;

        result = vkCreateImageView(m_Device, &viewInfo, nullptr, &m_ImageView);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create image view!");
    }

    VulkanImage::~VulkanImage()
    {
        if (m_ImageView != VK_NULL_HANDLE)
            vkDestroyImageView(m_Device, m_ImageView, nullptr);
        
        if (m_Image != VK_NULL_HANDLE)
            vkDestroyImage(m_Device, m_Image, nullptr);
        
        if (m_Memory != VK_NULL_HANDLE)
            vkFreeMemory(m_Device, m_Memory, nullptr);
    }
}