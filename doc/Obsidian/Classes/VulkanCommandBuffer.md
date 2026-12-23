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

# VulkanCommandBuffer

## Responsibility and interface

`Core::VulkanCommandBuffer` owns a command pool and the single primary command buffer allocated from it. Construction takes a borrowed logical-device handle and a queue-family index. The pool uses `VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT`, allowing the context to reset its individual command buffer before recording. `GetHandle()` returns that primary buffer.

## Ownership and use

Each [[VulkanFrameResource]] owns one instance. [[VulkanContext]] waits for that slot’s fence in `PrepareFrame`. `RecordCommandBuffer` resets and records the buffer. The fence goes on the command submission or a later empty submission if platform viewports are present. The context chooses the rendering commands. The wrapper manages allocation and lifetime. See [[Vulkan Frame Flow]] and [[Synchronization]].

[[Vulkan Utility]] also constructs a temporary instance for a one-time buffer copy. Its synchronous queue-idle wait completes work before the temporary pool is destroyed.

## Destruction constraints

The destructor destroys the pool, which implicitly frees the allocated command buffer. It does not wait for GPU work. Its owner must ensure that no submitted work still uses the command buffer before destruction. Context shutdown satisfies this through its device-idle wait. Reuse is protected by the frame fence. Copying is deleted, and no move operations are provided.

## Source

- [core/src/Graphics/Vulkan/VulkanCommandBuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanCommandBuffer.h)
- [core/src/Graphics/Vulkan/VulkanCommandBuffer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanCommandBuffer.cpp)
