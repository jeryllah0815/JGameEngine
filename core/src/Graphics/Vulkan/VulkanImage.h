#pragma once

#include <cstdint>
#include <volk.h>

namespace Core
{
    class VulkanImage
    {
    public:
        VulkanImage(VkDevice device,
                    VkPhysicalDevice physicalDevice,
                    uint32_t width,
                    uint32_t height,
                    VkFormat format,
                    VkImageUsageFlags usage,
                    VkImageAspectFlags aspect,
                    uint32_t mipLevels = 1,
                    VkSampleCountFlagBits sampleCount = VK_SAMPLE_COUNT_1_BIT);

        ~VulkanImage();

        void TransitionLayout(VkCommandBuffer commandBuffer, VkImageLayout oldLayout, VkImageLayout newLayout);
        void GenerateMipmaps(VkCommandBuffer commandBuffer, VkPhysicalDevice physicalDevice);

        VkImage GetHandle() const { return m_Image; }
        VkImageView GetView() const { return m_ImageView; }
        uint32_t GetWidth() const { return m_Width; }
        uint32_t GetHeight() const { return m_Height; }
        VkFormat GetFormat() const { return m_Format; }
        uint32_t GetMipLevels() const { return m_MipLevels; }
        VkSampleCountFlagBits GetSampleCount() const { return m_SampleCount; }

        VulkanImage(const VulkanImage&) = delete;
        VulkanImage& operator=(const VulkanImage&) = delete;
        VulkanImage(VulkanImage&&) = delete;
        VulkanImage& operator=(VulkanImage&&) = delete;

    private:
        VkDevice m_Device;

        VkImage m_Image = VK_NULL_HANDLE;
        VkDeviceMemory m_Memory = VK_NULL_HANDLE;
        VkImageView m_ImageView = VK_NULL_HANDLE;

        uint32_t m_Width = 0;
        uint32_t m_Height = 0;
        uint32_t m_MipLevels = 1;
        VkSampleCountFlagBits m_SampleCount = VK_SAMPLE_COUNT_1_BIT;
        VkFormat m_Format = VK_FORMAT_UNDEFINED;
    };
}
