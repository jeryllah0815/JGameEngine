---
type: class
status: implemented
subsystem: vulkan
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanMesh

Validates [[MeshData]] and owns device-local vertex and index buffers. `CreateVertexBuffer` and `CreateIndexBuffer` both call the file-local `CreateDeviceLocalBuffer` with their usage and read access. The stored count is the number of indices.

`Bind` binds the vertex buffer and a `VK_INDEX_TYPE_UINT32` index buffer. [[VulkanContext]] issues the indexed draw. See [[Mesh]], [[Buffer Upload Flow]] and [[VulkanBuffer]].

## Source

- [core/src/Graphics/Vulkan/VulkanMesh.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanMesh.h)
- [core/src/Graphics/Vulkan/VulkanMesh.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanMesh.cpp)
