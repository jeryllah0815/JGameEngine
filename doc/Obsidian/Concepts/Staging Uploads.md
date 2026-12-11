---
type: concept
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - vulkan
  - concept
---

# Staging Uploads

A staging buffer lets the CPU provide bytes for resources allocated in device-local memory. The current engine uses this for both demo vertices and indices.

1. [[VulkanContext]] creates a temporary [[VulkanBuffer]] with `TRANSFER_SRC` usage and host-visible, host-coherent memory.
2. `Upload()` maps the allocation, copies the bytes, and unmaps it.
3. A persistent destination buffer uses `TRANSFER_DST` plus vertex/index usage, with device-local memory.
4. [[Vulkan Utility]] records a copy and a transfer-write-to-consumer-read barrier using a temporary [[VulkanCommandBuffer]].
5. It submits to the graphics queue and waits idle before the temporary commands and staging allocation are destroyed.

Vertex copies target `VERTEX_INPUT` / `VERTEX_ATTRIBUTE_READ`; index copies target `VERTEX_INPUT` / `INDEX_READ`. The destination handle must be the corresponding vertex or index buffer. A legal but wrong destination can corrupt geometry without a validation error.

[[Buffer Upload Flow]] visualizes this sequence. [[Synchronization]] distinguishes memory visibility from resource lifetime. This helper is a synchronous initialization path, not an asynchronous streaming uploader.

[[UniformBufferObject]] data changes every frame and currently goes directly into a host-visible/coherent per-frame buffer; it does not use this staging path. Image staging and layout transitions for [[Planned VulkanImage]] are future work.

## Source

- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanBuffer.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanBuffer.cpp)
- [`core/src/Graphics/Vulkan/VulkanUtility.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanUtility.cpp)
