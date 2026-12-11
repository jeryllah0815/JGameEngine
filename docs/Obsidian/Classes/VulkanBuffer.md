---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanBuffer

## Responsibility and interface

`Core::VulkanBuffer` owns a `VkBuffer` and its bound `VkDeviceMemory`, while borrowing a logical device. Construction receives size, usage, memory properties, and a physical device for memory-type selection. It creates the buffer, queries actual memory requirements, allocates the required size, and binds the allocation. `GetHandle()` returns the buffer; `GetSize()` returns the requested logical size.

## Upload contract

`Upload(data, size, offset = 0)` supports memory created with both `HOST_VISIBLE` and `HOST_COHERENT`. It checks `offset <= m_Size`, then `size <= m_Size - offset` to avoid overflow in the bounds check. Zero-size uploads return without mapping; nonzero uploads require non-null data. Each upload maps the whole allocation, copies into the requested byte offset, and unmaps. Noncoherent flush handling and persistent mapping are not implemented.

[[VulkanFrameResource]] uses this for per-frame [[UniformBufferObject]] data. [[VulkanContext]] uses temporary host-visible buffers for [[Staging Uploads]], then [[Vulkan Utility]] copies into device-local vertex/index buffers. Usage flags distinguish these roles; the wrapper is not inherently a vertex buffer.

## Lifetime

The destructor destroys the buffer before freeing its memory. It does not synchronize GPU use. The caller must finish work before destruction or rewriting in-use data. Copying is deleted and movement is not provided. See [[Resource Ownership]] and [[Buffer Upload Flow]].

## Source

- Header: `core/src/Graphics/Vulkan/VulkanBuffer.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanBuffer.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanBuffer.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanBuffer.cpp)).
