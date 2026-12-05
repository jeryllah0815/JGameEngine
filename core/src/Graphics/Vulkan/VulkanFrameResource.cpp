#include "VulkanFrameResource.h"

namespace Core
{
    VulkanFrameResource::VulkanFrameResource(VkDevice device, uint32_t graphicsQueueFamily)
    : m_Device(device)
    {
        m_CommandBuffer = CreateUnique<VulkanCommandBuffer>(device, graphicsQueueFamily);
        ENGINE_LOG_INFO("CommandPool and Buffer Created!");
        
    }

    VulkanFrameResource::~VulkanFrameResource()
    {
        m_CommandBuffer.reset();
    }
}