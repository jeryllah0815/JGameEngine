---
type: concept
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - concept
---

# Synchronization

## Which object waits for which operation?

| Key | Owner | Purpose |
| --- | --- | --- |
| Frame slot | [[VulkanFrameResource]] | An initially signaled fence gates command buffer and uniform reuse |
| Frame slot | Same slot | Image-available semaphore is signaled by acquire |
| Image index | [[VulkanSwapchain]] | Render-finished semaphore is consumed by presentation |

[[VulkanContext]] waits for the current fence, records commands, then resets the fence immediately before queue submission. Waiting at `COLOR_ATTACHMENT_OUTPUT` protects access to the main image. If no image was acquired, submission omits the main wait and signal but still carries the slot fence.

A slot fence can signal before the presentation engine consumes its semaphore. Selecting render-finished by image keeps reuse tied to reacquisition. A frame slot can have a different number from the acquired image.

## Secondary windows

`RenderPlatformWindows` calls `WaitIdle` after rendering additional windows. This covers reads of the scene texture beyond the main submission, at a cost to CPU/GPU overlap. Replacing that wait requires tracking completion of those reads. See [[Vulkan Frame Flow]], [[Resource Ownership]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
