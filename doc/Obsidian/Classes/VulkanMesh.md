---
type: class
status: implemented
subsystem: vulkan
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanMesh

Validates [[MeshData]] and owns device-local vertex and index buffers. `CreateVertexBuffer` and `CreateIndexBuffer` both call the file-local `CreateDeviceLocalBuffer` with their usage and read access. The stored count is the number of indices.

`Bind` binds the vertex buffer and a `VK_INDEX_TYPE_UINT32` index buffer. [[VulkanContext]] issues the indexed draw. See [[Mesh]], [[Buffer Upload Flow]] and [[VulkanBuffer]].

## Source

- [core/src/Graphics/Vulkan/VulkanMesh.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanMesh.h)
- [core/src/Graphics/Vulkan/VulkanMesh.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanMesh.cpp)
