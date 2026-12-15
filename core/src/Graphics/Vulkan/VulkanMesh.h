#pragma once

#include <span>
#include <volk.h>

#include "Core/base.h"
#include "Graphics/Mesh.h"
#include "Graphics/Vertex.h"

namespace Core
{
    struct MeshData;
    class VulkanDevice;
    class VulkanBuffer;

    class VulkanMesh final : public Mesh
    {
    public:
        VulkanMesh(VulkanDevice& device, const MeshData& data);
        ~VulkanMesh() override;

        void Bind(VkCommandBuffer commandBuffer) const;
        
        uint32_t GetIndexCount() const override { return m_IndexCount; }
        
        VulkanMesh(const VulkanMesh&) = delete;
        VulkanMesh& operator=(const VulkanMesh&) = delete;
        VulkanMesh(VulkanMesh&&) = delete;
        VulkanMesh& operator=(VulkanMesh&&) = delete;
    private:
        void CreateVertexBuffer(VulkanDevice& vkDevice, std::span<const Vertex> vertices);
        void CreateIndexBuffer(VulkanDevice& vkDevice, std::span<const uint32_t> indices);
    private:
        Unique<VulkanBuffer> m_VertexBuffer;
        Unique<VulkanBuffer> m_IndexBuffer;

        uint32_t m_IndexCount = 0;
    };
}