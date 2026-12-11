---
type: concept
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - vulkan
  - concept
---

# Synchronization

Two frame slots allow CPU preparation to overlap GPU execution. They do not imply exactly two swapchain images. [[Vulkan Frame Flow]] shows the order.

| Primitive | Owner | Meaning in this engine |
| --- | --- | --- |
| Frame fence | [[VulkanFrameResource]] | Previous graphics submission using this slot has completed |
| Image-available semaphore | [[VulkanFrameResource]] | Acquisition releases the selected swapchain image for rendering |
| Render-finished semaphore | [[VulkanSwapChain]], one per image | Presentation waits for that image's rendering |
| Transfer buffer barrier | [[Vulkan Utility]] | Transfer writes become visible to the requested vertex/index reads |

## Required order

Wait for the current slot's initially-signalled fence, acquire an image, upload that slot's uniforms, and record commands. Reset its fence only immediately before graphics submission. An out-of-date acquisition returns before the reset, avoiding a fence that would never be signalled.

Acquisition's semaphore is waited at `COLOR_ATTACHMENT_OUTPUT`. The graphics submit signals the image-indexed render-finished semaphore and the frame fence. Presentation waits on the semaphore. The slot advances after submission/presentation handling.

Host-coherent uniform memory avoids an explicit flush, but it does not make CPU writes safe while the GPU reads; the slot fence supplies that lifetime protection. See [[Descriptors and Uniforms]].

## Coarse waits

[[Swapchain Recreation]] and shutdown call `vkDeviceWaitIdle()`. [[Staging Uploads]] currently uses `vkQueueWaitIdle()` for each initialization transfer. These simple waits are not performed every normal draw frame.

A graphics fence is not a universal proof that presentation has retired all resources. Future asynchronous swapchain retirement needs its own presentation-lifetime design; the current implementation uses the coarse idle strategy. There is no dedicated transfer queue or timeline semaphore system.

## Source

- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanFrameResource.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [`core/src/Graphics/Vulkan/VulkanUtility.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanUtility.cpp)
