---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanSwapChain

## Responsibility and interface

`Core::VulkanSwapChain` owns a `VkSwapchainKHR`, one image view per swapchain image, and one render-finished semaphore per image. It borrows [[Window]] and [[VulkanDevice]]. `Init(window, device, surface)` chooses settings and creates those resources. `AcquireNextImage(semaphore, imageIndex)` uses an effectively unlimited timeout and returns Vulkan's result to [[VulkanContext]]. `Present(queue, imageIndex)` waits on that image's render-finished semaphore.

## Selection rules

- Prefer `B8G8R8A8_SRGB` with `SRGB_NONLINEAR`; otherwise take the first format.
- Prefer MAILBOX presentation; fall back to FIFO.
- Use the surface's fixed extent when provided; otherwise clamp SDL pixel dimensions to its limits.
- Request minimum image count plus one, clamped by a nonzero maximum.
- Use concurrent image sharing when graphics/present queue families differ; otherwise exclusive sharing.

## Ownership and indexing

Swapchain image handles are retrieved from Vulkan and are not separately allocated or freed by this class. It destroys its views, per-image semaphores, and swapchain in `Shutdown()`; its destructor calls that method. [[VulkanFramebuffer]] borrows each view. Framebuffers must be released before their views. The caller waits for relevant work before cleanup.

Image count is independent of the two [[VulkanFrameResource]] slots. During [[Swapchain Recreation]], images, views, and image-indexed semaphores are replaced together. See [[Swapchain]] and [[Synchronization]].

## Source

- Header: `core/src/Graphics/Vulkan/VulkanSwapChain.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanSwapChain.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanSwapChain.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanSwapChain.cpp)).
