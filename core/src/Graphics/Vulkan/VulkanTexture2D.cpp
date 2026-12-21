#include "pch.h"
#include "VulkanTexture2D.h"

#include <utility>
#include <bit>

#include "VulkanDevice.h"
#include "VulkanBuffer.h"
#include "VulkanUtility.h"
#include "Graphics/ImageLoader.h"

namespace Core
{
    namespace
    {
        Unique<VulkanImage> UploadImageRGBA8(VulkanDevice& vkDevice, const ImageData& imageData, VkFormat format)
        {
            const VkDevice device = vkDevice.GetLogicalDevice();
            const VkPhysicalDevice physicalDevice = vkDevice.GetPhysicalDevice();
            ENGINE_CORE_ASSERT(imageData.Width > 0 && imageData.Height > 0,
                               "Image upload requires positive dimensions!");

            const uint32_t width = imageData.Width, height = imageData.Height;
            const VkDeviceSize imageSize = static_cast<VkDeviceSize>(width) * height * 4;

            const uint32_t largestDimension = width > height ? width : height;
            const uint32_t mipLevels = std::bit_width(largestDimension);

            ENGINE_CORE_ASSERT(!imageData.Pixels.empty() && imageData.Pixels.size() == imageSize,
                               "RGBA8 pixel data does not match image dimensions!");

            VulkanBuffer stagingBuffer(device,
                                       physicalDevice,
                                       imageSize,
                                       VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                                       VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

            stagingBuffer.Upload(imageData.Pixels.data(), imageSize);

            auto image = CreateUnique<VulkanImage>(device,
                                                   physicalDevice,
                                                   width,
                                                   height,
                                                   format,
                                                   VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                                                       VK_IMAGE_USAGE_SAMPLED_BIT,
                                                   VK_IMAGE_ASPECT_COLOR_BIT,
                                                   mipLevels);

            Vulkan::Utility::SubmitImmediate(
                vkDevice,
                [&](VkCommandBuffer commandBuffer)
                {
                    image->TransitionLayout(
                        commandBuffer, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);

                    Vulkan::Utility::CopyBufferToImage(
                        commandBuffer, stagingBuffer.GetHandle(), image->GetHandle(), width, height);

                    image->GenerateMipmaps(commandBuffer, physicalDevice);
                });

            return image;
        }
    }

    VulkanTexture2D::VulkanTexture2D(VkDevice device,
                                     Unique<VulkanImage> image,
                                     float anisotropy,
                                     VkSamplerAddressMode addressMode)
        : m_Device(device)
        , m_Image(std::move(image))
    {
        ENGINE_CORE_ASSERT(m_Device != VK_NULL_HANDLE, "Texture requires a valid device!");

        ENGINE_CORE_ASSERT(m_Image != nullptr, "Texture requires an image!");

        CreateSampler(anisotropy, addressMode);
    }

    VulkanTexture2D::~VulkanTexture2D()
    {
        if (m_Sampler != VK_NULL_HANDLE)
            vkDestroySampler(m_Device, m_Sampler, nullptr);
    }

    Unique<VulkanTexture2D> VulkanTexture2D::Create(VulkanDevice& device,
                                                    const ImageData& imageData,
                                                    TextureColorSpace colorSpace)
    {
        ENGINE_CORE_ASSERT(device.GetLogicalDevice() != VK_NULL_HANDLE && device.GetPhysicalDevice() != VK_NULL_HANDLE,
                           "Texture Creation requires an initialized device!");

        const VkFormat format =
            colorSpace == TextureColorSpace::SRGB ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM;
        auto image = UploadImageRGBA8(device, imageData, format);

        return CreateUnique<VulkanTexture2D>(
            device.GetLogicalDevice(), std::move(image), device.GetSamplerAnisotropy());
    }

    Unique<VulkanTexture2D> VulkanTexture2D::CreateColorAttachment(VulkanDevice& device,
                                                                   uint32_t width,
                                                                   uint32_t height,
                                                                   VkFormat format)
    {
        ENGINE_CORE_ASSERT(width > 0 && height > 0, "Color attachment dimensions must be positive!");

        ENGINE_CORE_ASSERT(format != VK_FORMAT_UNDEFINED, "Color attachment requires a valid format!");

        const VkDevice logicalDevice = device.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = device.GetPhysicalDevice();

        ENGINE_CORE_ASSERT(logicalDevice != VK_NULL_HANDLE && physicalDevice != VK_NULL_HANDLE,
                           "Color attachment requires an initialized device!");

        auto image = CreateUnique<VulkanImage>(logicalDevice,
                                               physicalDevice,
                                               width,
                                               height,
                                               format,
                                               VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                                               VK_IMAGE_ASPECT_COLOR_BIT,
                                               1,
                                               VK_SAMPLE_COUNT_1_BIT);

        return CreateUnique<VulkanTexture2D>(
            logicalDevice, std::move(image), 1.0f, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE);
    }

    void VulkanTexture2D::CreateSampler(float anisotropy, VkSamplerAddressMode addressMode)
    {
        ENGINE_CORE_ASSERT(anisotropy >= 1.0f, "Sampler anisotropy must be at least 1!");

        VkSamplerCreateInfo samplerInfo{};
        samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        samplerInfo.magFilter = VK_FILTER_LINEAR;
        samplerInfo.minFilter = VK_FILTER_LINEAR;

        samplerInfo.addressModeU = addressMode;
        samplerInfo.addressModeV = addressMode;
        samplerInfo.addressModeW = addressMode;

        samplerInfo.anisotropyEnable = anisotropy > 1.0f ? VK_TRUE : VK_FALSE;
        samplerInfo.maxAnisotropy = anisotropy;

        samplerInfo.compareEnable = VK_FALSE;
        samplerInfo.compareOp = VK_COMPARE_OP_ALWAYS;

        samplerInfo.mipmapMode = VK_SAMPLER_MIPMAP_MODE_LINEAR;
        samplerInfo.mipLodBias = 0.0f;
        samplerInfo.minLod = 0.0f;
        samplerInfo.maxLod = static_cast<float>(m_Image->GetMipLevels() - 1);

        samplerInfo.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_BLACK;
        samplerInfo.unnormalizedCoordinates = VK_FALSE;

        const VkResult result = vkCreateSampler(m_Device, &samplerInfo, nullptr, &m_Sampler);
        ENGINE_CORE_ASSERT(result == VK_SUCCESS, "Failed to create texture sampler!");
    }
}
