#pragma once

#include <volk.h>
#include <vector>
#include <format>
#include <functional>

#include "Core/base.h"

namespace Core
{
    class VulkanDevice;

    namespace Vulkan::Utility
    {
        template<typename T, typename Function, typename... Args>
        std::vector<T> Enumerate(
            Function function,
            Args... args)
        {
            std::vector<T> items;

            while (true)
            {
                uint32_t count = 0;

                VkResult result = function(
                    args...,
                    &count,
                    nullptr);

                ENGINE_CORE_ASSERT(
                    result == VK_SUCCESS,
                    std::format(
                        "Failed to query Vulkan item count: {}",
                        static_cast<int>(result)));

                if (count == 0)
                    return {};

                items.resize(count);

                result = function(
                    args...,
                    &count,
                    items.data());

                if (result == VK_INCOMPLETE)
                    continue;

                ENGINE_CORE_ASSERT(
                    result == VK_SUCCESS,
                    std::format(
                        "Failed to enumerate Vulkan items: {}",
                        static_cast<int>(result)));

                items.resize(count);

                return items;
            }
        }


        void SubmitImmediate(
            VulkanDevice& device, 
            const std::function<void(VkCommandBuffer)>& record);

        void CopyBuffer(
            VulkanDevice& device,
            VkBuffer source,
            VkBuffer destination,
            VkDeviceSize size,
            VkPipelineStageFlags destinationStage,
            VkAccessFlags destinationAccess);

        void CopyBufferToImage(
            VkCommandBuffer commandBuffer,
            VkBuffer source, 
            VkImage destination, 
            uint32_t width, 
            uint32_t height);

        uint32_t FindMemoryType(
            VkPhysicalDevice physicalDevice,
            uint32_t typeFilter,
            VkMemoryPropertyFlags properties);
    }
}