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

# VulkanFrameResource

One of two reusable frame slots. It owns a [[VulkanCommandBuffer]], a host-visible [[VulkanBuffer]], the camera descriptor pool and set, a signaled-at-creation fence and an image-available semaphore.

`WaitUntilAvailable` guards CPU writes and command reuse. `UpdateUniformBuffer` writes [[UniformBufferObject]]. `ResetFence` runs immediately before submission. The render-finished semaphore belongs to the acquired image in [[VulkanSwapchain]]. See [[Synchronization]] and [[Vulkan Frame Flow]].

## Source

- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
