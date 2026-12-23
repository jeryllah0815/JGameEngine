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

# VulkanFrameResource

One of two reusable frame slots. It owns a [[VulkanCommandBuffer]], a host-visible [[VulkanBuffer]], the camera descriptor pool and set, a signaled-at-creation fence and an image-available semaphore.

`VulkanContext::PrepareFrame` calls `WaitUntilAvailable` before [[Scene Target Resize]], CPU writes or command reuse. `UpdateUniformBuffer` writes [[UniformBufferObject]]. `ResetFence` runs immediately before submission. With multiple ImGui viewports the graphics queue receives this fence in a separate empty submit after platform rendering. The render-finished semaphore belongs to the acquired image in [[VulkanSwapchain]]. See [[Synchronization]] and [[Vulkan Frame Flow]].

## Source

- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
