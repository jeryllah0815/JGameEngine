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

# VulkanSwapchain

Owns `VkSwapchainKHR`, image views and one render-finished semaphore per returned image. Its image handles remain owned by Vulkan. The device pointer is borrowed. `GetMinImageCount` reports the cached surface minimum, distinct from `GetImageViews().size()`.

`QuerySwapchainSupport` and `ChooseSwapExtent` inform creation. `AcquireNextImage` returns a `VkResult` and supplies the acquired image index through an output parameter on success or suboptimal acquisition.
`Present` uses the corresponding render-finished semaphore. [[VulkanContext]] keeps an acquired suboptimal image usable for the current frame. An out-of-date acquire skips the main pass. Either out-of-date result bypasses the ordinary 50 ms delay when rebuilding.

See [[Swapchain]], [[Vulkan Structs]], [[Synchronization]] and [[Swapchain Recreation]].

[[CPU Profiling]] includes the elapsed host calls to acquire and present. These can include waiting for a free image or presentation pacing.

## Source

- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
