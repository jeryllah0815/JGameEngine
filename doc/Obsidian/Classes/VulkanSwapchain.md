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

# VulkanSwapchain

Owns `VkSwapchainKHR`, image views and one render-finished semaphore per returned image. Its image handles remain owned by Vulkan. The device pointer is borrowed. `GetMinImageCount` reports the cached surface minimum, distinct from `GetImageViews().size()`.

`QuerySwapchainSupport` and `ChooseSwapExtent` inform creation. `AcquireNextImage` returns a `VkResult` and supplies the acquired image index through an output parameter on success or suboptimal acquisition.
`Present` uses the corresponding render-finished semaphore. The caller handles out-of-date and suboptimal statuses.

See [[Swapchain]], [[Vulkan Structs]], [[Synchronization]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
