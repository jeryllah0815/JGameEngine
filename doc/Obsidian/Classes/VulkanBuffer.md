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

# VulkanBuffer

Owns a Vulkan buffer and bound device memory. The constructor queries the allocation requirements, selects memory via [[Vulkan Utility]] and binds it. `GetSize` reports the requested logical size.

`Upload` requires host-visible coherent memory. It checks the offset, then compares the byte count with `m_Size - offset`. A zero-byte upload returns early. Otherwise it maps the allocation, copies at the byte offset and unmaps.

[[VulkanFrameResource]] writes per-frame data directly. [[VulkanMesh]] and [[VulkanTexture2D]] use temporary staging buffers. Ensure GPU completion before freeing or rewriting in-use data. See [[Buffer Upload Flow]].

## Source

- [core/src/Graphics/Vulkan/VulkanBuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanBuffer.h)
- [core/src/Graphics/Vulkan/VulkanBuffer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanBuffer.cpp)
