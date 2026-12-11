---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanFrameResource

## Responsibility and interface

`Core::VulkanFrameResource` groups resources belonging to one reusable frame slot. [[VulkanContext]] owns two instances and cycles `m_CurrentFrame` modulo two.

Each instance owns:

- A [[VulkanCommandBuffer]] containing a pool and primary command buffer.
- An initially signaled frame fence and image-available semaphore.
- A host-visible, host-coherent [[VulkanBuffer]] sized for [[UniformBufferObject]].
- A descriptor pool and one descriptor set that points binding 0 at that buffer.

The constructor borrows device handles and receives the descriptor-set layout from [[VulkanPipeline]]. `WaitUntilAvailable()` waits indefinitely for the fence. `ResetFence()` is separate so out-of-date image acquisition can return without leaving an unsignaled fence. `UpdateUniformBuffer(data)` copies matrix bytes; getters expose handles needed by submission and recording.

## Lifetime and indexing

The context waits for a slot's fence before updating its uniform buffer or recording its command buffer. These resources follow the frame-slot index, not the acquired image index. Render-finished semaphores belong to [[VulkanSwapChain]] instead. See [[Synchronization]] and [[Descriptors and Uniforms]].

Destruction releases the descriptor pool (implicitly freeing its set), uniform buffer, sync objects, and command-buffer wrapper. The destructor does not wait for GPU completion; the context must do so first. Copying is deleted. Frame resources survive [[Swapchain Recreation]] while their command buffers are reset after device idle.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanFrameResource.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanFrameResource.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)).
