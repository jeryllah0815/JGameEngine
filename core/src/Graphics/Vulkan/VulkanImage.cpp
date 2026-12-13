#include "pch.h"
#include "VulkanImage.h"

#include <cstdlib>
#include <bit>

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
        VkImageAspectFlags aspect,
        uint32_t mipLevels)
    : m_Device(device)
    , m_Width(width)
    , m_Height(height)
    , m_MipLevels(mipLevels)
    , m_Format(format)
    {
        ENGINE_CORE_ASSERT(device != VK_NULL_HANDLE && physicalDevice != VK_NULL_HANDLE, "Image creation requires valid devices!");
        ENGINE_CORE_ASSERT(width > 0 && height > 0, "Image dimensions must be greater than zero!");

        const uint32_t largestDimension = width > height ? width : height;
        const uint32_t maxMipLevels = std::bit_width(largestDimension);
        ENGINE_CORE_ASSERT(mipLevels > 0 && mipLevels <= maxMipLevels, "Invalid mip-level count for image dimensons!");

        VkImageCreateInfo imageInfo{};
        imageInfo.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        imageInfo.imageType = VK_IMAGE_TYPE_2D;
        imageInfo.extent = {m_Width, m_Height, 1};
        imageInfo.mipLevels = m_MipLevels;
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
        viewInfo.subresourceRange.levelCount = m_MipLevels;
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

    void VulkanImage::TransitionLayout(VkCommandBuffer commandBuffer, VkImageLayout oldLayout, VkImageLayout newLayout)
    {
        ENGINE_CORE_ASSERT(commandBuffer != VK_NULL_HANDLE, "Image transition requires a command buffer!");
        ENGINE_CORE_ASSERT(m_Image != VK_NULL_HANDLE, "Image transition requires an image!");

        VkImageMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.oldLayout = oldLayout;
        barrier.newLayout = newLayout;

        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        
        barrier.image = m_Image;
        barrier.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
        barrier.subresourceRange.baseMipLevel = 0;
        barrier.subresourceRange.levelCount = m_MipLevels;
        barrier.subresourceRange.baseArrayLayer = 0;
        barrier.subresourceRange.layerCount = 1;

        VkPipelineStageFlags sourceStage = 0;
        VkPipelineStageFlags destinationStage = 0;
        

        if (oldLayout == VK_IMAGE_LAYOUT_UNDEFINED &&
            newLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL)
        {
            barrier.srcAccessMask = 0;
            barrier.dstAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;

            sourceStage = VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
            destinationStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
        }
        else if (
            oldLayout == VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL &&
            newLayout == VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL)
        {
            barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
            barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;

            sourceStage = VK_PIPELINE_STAGE_TRANSFER_BIT;
            destinationStage = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        }
        else
        {
            ENGINE_CORE_ASSERT(false, "Unsupported image layout transition!");
            std::abort();
        }
        
        vkCmdPipelineBarrier(
            commandBuffer,
            sourceStage,
            destinationStage,
            0,
            0,
            nullptr,
            0,
            nullptr,
            1,
            &barrier);
    }
}