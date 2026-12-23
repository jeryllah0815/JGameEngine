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

# Vulkan Utility

`Core::Vulkan::Utility` groups operations shared by Vulkan resource owners.

| Function | Contract |
| --- | --- |
| `Enumerate` | Query count and data, retry an incomplete result |
| `FindMemoryType` | Match the memory type mask and required flags for [[VulkanBuffer]] or [[VulkanImage]] |
| `SubmitImmediate` | Record a callback in a temporary [[VulkanCommandBuffer]], submit and wait for queue idle |
| `CopyBuffer` | Copy bytes and issue a barrier for the requested destination stage and access |
| `CopyBufferToImage` | Record a base-level copy into a transfer destination image |

The caller of `CopyBufferToImage` supplies the command buffer and arranges the image layout. See [[Buffer Upload Flow]] and [[Texture Upload]].

## Source

- [core/src/Graphics/Vulkan/VulkanUtility.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanUtility.h)
- [core/src/Graphics/Vulkan/VulkanUtility.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanUtility.cpp)
