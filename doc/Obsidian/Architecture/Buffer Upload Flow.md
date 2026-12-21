---
type: architecture
status: implemented
subsystem: architecture
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - architecture
  - diagram
---

# Buffer Upload Flow

[[DemoScene]] supplies processed [[MeshData]] to [[GraphicsContext]]. [[VulkanMesh]] validates the indices and sends vertex and index spans through separate entry points backed by `CreateDeviceLocalBuffer`.

```mermaid
sequenceDiagram
    participant M as VulkanMesh
    participant S as Staging buffer
    participant U as Vulkan Utility
    participant G as Graphics queue
    participant D as Device local buffer
    M->>S: Allocate host visible coherent memory
    M->>S: Upload bytes
    M->>D: Allocate transfer destination and final usage
    M->>U: CopyBuffer with destination access
    U->>G: SubmitImmediate records copy and barrier
    G->>D: Transfer write then vertex input read
    U->>G: Wait for queue idle
    U-->>M: Return after completion
    M->>S: Release temporary buffer
```

The destination access is vertex attribute read for vertices or index read for 32-bit indices. The buffer barrier makes writes visible to vertex input. Waiting also lets the local staging allocation go out of scope safely.

Compare [[Texture Upload]] for image barriers and [[UniformBufferObject]] for per-frame CPU writes. See [[Vulkan Utility]], [[VulkanBuffer]] and [[Staging Uploads]].

## Source

- [core/src/Graphics/Vulkan/VulkanMesh.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanMesh.h)
- [core/src/Graphics/Vulkan/VulkanMesh.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanMesh.cpp)
- [core/src/Graphics/Vulkan/VulkanBuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanBuffer.h)
- [core/src/Graphics/Vulkan/VulkanBuffer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanBuffer.cpp)
- [core/src/Graphics/Vulkan/VulkanUtility.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanUtility.h)
- [core/src/Graphics/Vulkan/VulkanUtility.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanUtility.cpp)
