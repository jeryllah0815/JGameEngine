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

# Vulkan Structs

`QueueFamilyIndices` stores optional graphics and presentation family indices. `IsComplete` checks presence. [[VulkanDevice]] additionally requires matching indices for the current editor path.

`SwapchainSupportDetails` groups the surface capabilities, formats and present modes returned by [[VulkanSwapchain]]. Refresh these during [[Swapchain Recreation]] because supported extents and formats can change.

## Source

- [core/src/Graphics/Vulkan/VulkanStructs.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanStructs.h)
- [core/src/Graphics/Vulkan/VulkanDevice.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanDevice.h)
- [core/src/Graphics/Vulkan/VulkanDevice.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanDevice.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
