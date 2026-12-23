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

# VulkanBuffer

Owns a Vulkan buffer and bound device memory. The constructor queries the allocation requirements, selects memory via [[Vulkan Utility]] and binds it. `GetSize` reports the requested logical size.

`Upload` requires host-visible coherent memory. It checks the offset, then compares the byte count with `m_Size - offset`. A zero-byte upload returns early. Otherwise it maps the allocation, copies at the byte offset and unmaps.

[[VulkanFrameResource]] writes per-frame data directly. [[VulkanMesh]] and [[VulkanTexture2D]] use temporary staging buffers. Ensure GPU completion before freeing or rewriting in-use data. See [[Buffer Upload Flow]].

## Source

- [core/src/Graphics/Vulkan/VulkanBuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanBuffer.h)
- [core/src/Graphics/Vulkan/VulkanBuffer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanBuffer.cpp)
