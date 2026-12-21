---
type: class
status: implemented
subsystem: vulkan
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanFrameResource

One of two reusable frame slots. It owns a [[VulkanCommandBuffer]], a host-visible [[VulkanBuffer]], the camera descriptor pool and set, a signaled-at-creation fence and an image-available semaphore.

`WaitUntilAvailable` guards CPU writes and command reuse. `UpdateUniformBuffer` writes [[UniformBufferObject]]. `ResetFence` runs immediately before submission. The render-finished semaphore belongs to the acquired image in [[VulkanSwapchain]]. See [[Synchronization]] and [[Vulkan Frame Flow]].

## Source

- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
