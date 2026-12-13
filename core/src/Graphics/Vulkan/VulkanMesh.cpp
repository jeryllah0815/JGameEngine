#include "pch.h"
#include "VulkanMesh.h"

#include <limits>

#include "Graphics/MeshData.h"
#include "VulkanBuffer.h"
#include "VulkanDevice.h"
#include "VulkanUtility.h"

namespace Core
{
    VulkanMesh::VulkanMesh(VulkanDevice& device, const MeshData& data)
    {
        ENGINE_CORE_ASSERT(!data.Vertices.empty(), "Mesh vertices cannot be empty!");
        ENGINE_CORE_ASSERT(!data.Indices.empty(), "Mesh indices cannot be empty!");
        ENGINE_CORE_ASSERT(data.Indices.size() <= std::numeric_limits<uint32_t>::max(), "Mesh has too many indices!");

        for (const uint16_t index : data.Indices)
        {
            ENGINE_CORE_ASSERT(index < data.Vertices.size(), "Mesh Index references a missing vertex!");
        }

        CreateVertexBuffer(device, data.Vertices);
        CreateIndexBuffer(device, data.Indices);
    }

    VulkanMesh::~VulkanMesh() = default;
    
    void VulkanMesh::Bind(VkCommandBuffer commandBuffer) const
    {
        const VkBuffer vertexBuffer = m_VertexBuffer->GetHandle();
        const VkDeviceSize offset = 0;

        vkCmdBindVertexBuffers(commandBuffer, 0, 1, &vertexBuffer, &offset);
        vkCmdBindIndexBuffer(commandBuffer, m_IndexBuffer->GetHandle(), 0, VK_INDEX_TYPE_UINT16);
    }

    void VulkanMesh::CreateVertexBuffer(VulkanDevice& vkDevice, std::span<const Vertex> vertices)
    {
        ENGINE_CORE_ASSERT(!vertices.empty(), "Vertex data cannot be empty!");
    
        const VkDeviceSize bufferSize = static_cast<VkDeviceSize>(vertices.size_bytes());
        
        const VkDevice device = vkDevice.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = vkDevice.GetPhysicalDevice();
        VulkanBuffer stagingBuffer(
            device,
            physicalDevice, 
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        stagingBuffer.Upload(vertices.data(), bufferSize);

        m_VertexBuffer = CreateUnique<VulkanBuffer>(
            device,
            physicalDevice,
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

        Vulkan::Utility::CopyBuffer(
            vkDevice, 
            stagingBuffer.GetHandle(),
            m_VertexBuffer->GetHandle(),
            bufferSize,
            VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
            VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT);
    }

    void VulkanMesh::CreateIndexBuffer(VulkanDevice& vkDevice, std::span<const uint16_t> indices)
    {
        ENGINE_CORE_ASSERT(!indices.empty(), "Index data cannot be empty!");
        
        m_IndexCount = static_cast<uint32_t>(indices.size());

        const VkDeviceSize bufferSize = static_cast<VkDeviceSize>(indices.size_bytes());

        const VkDevice device = vkDevice.GetLogicalDevice();
        const VkPhysicalDevice physicalDevice = vkDevice.GetPhysicalDevice();

        VulkanBuffer stagingBuffer(
            device,
            physicalDevice, 
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
        stagingBuffer.Upload(indices.data(), bufferSize);
        
        m_IndexBuffer = CreateUnique<VulkanBuffer>(
            device,
            physicalDevice,
            bufferSize,
            VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT
        );

         Vulkan::Utility::CopyBuffer(
            vkDevice, 
            stagingBuffer.GetHandle(),
            m_IndexBuffer->GetHandle(),
            bufferSize,
            VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
            VK_ACCESS_INDEX_READ_BIT);
    }
}