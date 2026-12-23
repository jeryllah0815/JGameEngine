---
type: concept
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - graphics
  - concept
---

# Staging Uploads

Device-local memory is useful for repeated GPU reads. A temporary host-visible allocation provides the CPU write path. The engine uses coherent staging memory, so its upload method does not flush noncoherent ranges.

- [[VulkanMesh]] uses a buffer copy and a memory barrier. See [[Buffer Upload Flow]].
- [[VulkanTexture2D]] uses a buffer-to-image copy and layout transitions. See [[Texture Upload]].
- [[VulkanFrameResource]] updates a host-visible uniform buffer directly after the slot fence.

`SubmitImmediate` waits for the graphics queue to finish. This makes short-lived staging buffers easy to release, but frequent uploads during gameplay would serialize work. See [[Vulkan Utility]] and [[VulkanBuffer]].

## Source

- [core/src/Graphics/Vulkan/VulkanUtility.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanUtility.h)
- [core/src/Graphics/Vulkan/VulkanUtility.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanUtility.cpp)
- [core/src/Graphics/Vulkan/VulkanMesh.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanMesh.h)
- [core/src/Graphics/Vulkan/VulkanMesh.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanMesh.cpp)
- [core/src/Graphics/Vulkan/VulkanTexture2D.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanTexture2D.h)
- [core/src/Graphics/Vulkan/VulkanTexture2D.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanTexture2D.cpp)
- [core/src/Graphics/Vulkan/VulkanBuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanBuffer.h)
- [core/src/Graphics/Vulkan/VulkanBuffer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanBuffer.cpp)
