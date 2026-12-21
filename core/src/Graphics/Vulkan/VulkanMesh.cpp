#include "pch.h"
#include "VulkanMesh.h"

#include <cstddef>
#include <limits>

#include "Graphics/MeshData.h"
#include "VulkanBuffer.h"
#include "VulkanDevice.h"
#include "VulkanUtility.h"

namespace Core
{
    namespace
    {
        Unique<VulkanBuffer> CreateDeviceLocalBuffer(VulkanDevice& vkDevice,
                                                     std::span<const std::byte> data,
                                                     VkBufferUsageFlags usage,
                                                     VkAccessFlags destinationAccess)
        {
            ENGINE_CORE_ASSERT(!data.empty(), "Buffer data cannot be empty!");

            const VkDevice device = vkDevice.GetLogicalDevice();
            const VkPhysicalDevice physicalDevice = vkDevice.GetPhysicalDevice();
            const VkDeviceSize bufferSize = static_cast<VkDeviceSize>(data.size_bytes());

            VulkanBuffer stagingBuffer(device,
                                       physicalDevice,
                                       bufferSize,
                                       VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
                                       VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);
            stagingBuffer.Upload(data.data(), bufferSize);

            auto buffer = CreateUnique<VulkanBuffer>(device,
                                                     physicalDevice,
                                                     bufferSize,
                                                     VK_BUFFER_USAGE_TRANSFER_DST_BIT | usage,
                                                     VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);

            Vulkan::Utility::CopyBuffer(vkDevice,
                                        stagingBuffer.GetHandle(),
                                        buffer->GetHandle(),
                                        bufferSize,
                                        VK_PIPELINE_STAGE_VERTEX_INPUT_BIT,
                                        destinationAccess);

            return buffer;
        }
    }

    VulkanMesh::VulkanMesh(VulkanDevice& device, const MeshData& data)
    {
        ENGINE_CORE_ASSERT(!data.Vertices.empty(), "Mesh vertices cannot be empty!");
        ENGINE_CORE_ASSERT(!data.Indices.empty(), "Mesh indices cannot be empty!");
        ENGINE_CORE_ASSERT(data.Indices.size() <= std::numeric_limits<uint32_t>::max(), "Mesh has too many indices!");

        for (const auto index : data.Indices)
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
        vkCmdBindIndexBuffer(commandBuffer, m_IndexBuffer->GetHandle(), 0, VK_INDEX_TYPE_UINT32);
    }

    void VulkanMesh::CreateVertexBuffer(VulkanDevice& vkDevice, std::span<const Vertex> vertices)
    {
        m_VertexBuffer = CreateDeviceLocalBuffer(
            vkDevice, std::as_bytes(vertices), VK_BUFFER_USAGE_VERTEX_BUFFER_BIT, VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT);
    }

    void VulkanMesh::CreateIndexBuffer(VulkanDevice& vkDevice, std::span<const uint32_t> indices)
    {
        m_IndexCount = static_cast<uint32_t>(indices.size());

        m_IndexBuffer = CreateDeviceLocalBuffer(
            vkDevice, std::as_bytes(indices), VK_BUFFER_USAGE_INDEX_BUFFER_BIT, VK_ACCESS_INDEX_READ_BIT);
    }
}
