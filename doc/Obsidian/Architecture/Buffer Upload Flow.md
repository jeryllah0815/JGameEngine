---
type: diagram
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagram
  - rendering
---

# Buffer Upload Flow

[[VulkanContext]] initializes the shared geometry through a host-visible staging [[VulkanBuffer]], then copies to a device-local destination. The same [[Vulkan Utility]] function supports both vertex and index transfers by accepting destination stage/access masks.

```mermaid
sequenceDiagram
    participant C as VulkanContext
    participant S as Staging VulkanBuffer
    participant D as Device-local VulkanBuffer
    participant U as Vulkan Utility
    participant Q as Graphics queue
    C->>S: Allocate TRANSFER_SRC, HOST_VISIBLE + HOST_COHERENT
    C->>S: Upload CPU bytes: map, memcpy, unmap
    C->>D: Allocate TRANSFER_DST + VERTEX_BUFFER or INDEX_BUFFER
    C->>U: CopyBuffer(source, destination, size, destination masks)
    U->>U: Create temporary VulkanCommandBuffer and pool
    U->>U: Begin ONE_TIME_SUBMIT recording
    U->>U: Record vkCmdCopyBuffer
    U->>U: Record transfer-write to destination-read barrier
    U->>Q: Submit copy command buffer
    U->>Q: vkQueueWaitIdle
    Q-->>U: Copy completed
    U->>U: Destroy temporary command pool
    U-->>C: Return
    C->>S: Scope exit destroys staging buffer and memory
```

[[VulkanDevice]] supplies the logical/physical devices, graphics queue, and its family. [[VulkanCommandBuffer]] owns the temporary command pool and primary command buffer. The staging allocation remains alive until `CopyBuffer()` completes.

## Current copy contracts

| Destination | Buffer usage | Destination stage | Destination access |
|---|---|---|---|
| Vertex data | `TRANSFER_DST` + `VERTEX_BUFFER` | `VERTEX_INPUT` | `VERTEX_ATTRIBUTE_READ` |
| Index data | `TRANSFER_DST` + `INDEX_BUFFER` | `VERTEX_INPUT` | `INDEX_READ` |

The barrier starts at `TRANSFER` with `TRANSFER_WRITE`; it covers the destination byte range. Both operations use the graphics queue, so no queue-family ownership transfer is recorded. Both copy offsets are currently zero.

`VulkanBuffer::Upload()` validates host-visible/coherent memory and bounds using `size <= bufferSize - offset`. It maps the allocation, copies the requested bytes, and unmaps. The GPU allocation size comes from Vulkan memory requirements, rather than only the requested payload size.

## Limits and related paths

Queue-idle waiting makes this initialization path simple and synchronous. It is not yet a streaming upload scheduler. [[Staging Uploads]] explains the reason for staging; [[Synchronization]] explains the barrier and CPU wait roles.

Per-frame [[UniformBufferObject]] data follows a different path: [[VulkanFrameResource]] uploads directly to its host-visible/coherent uniform buffer after its fence wait. [[Descriptors and Uniforms]] connects that buffer to the vertex shader. Texture image upload is future work in [[Planned VulkanImage]], not implemented by this buffer-only copy function.

## Sources

- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanUtility.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanUtility.cpp)
- [`core/src/Graphics/Vulkan/VulkanBuffer.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanBuffer.cpp)
- [`core/src/Graphics/Vulkan/VulkanCommandBuffer.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanCommandBuffer.cpp)
