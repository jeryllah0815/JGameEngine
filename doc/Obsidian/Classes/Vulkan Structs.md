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

# Vulkan Structs

`QueueFamilyIndices` stores optional graphics and presentation family indices. `IsComplete` checks presence. [[VulkanDevice]] additionally requires matching indices for the current editor path.

`SwapchainSupportDetails` groups the surface capabilities, formats and present modes returned by [[VulkanSwapchain]]. Refresh these during [[Swapchain Recreation]] because supported extents and formats can change.

## Source

- [core/src/Graphics/Vulkan/VulkanStructs.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanStructs.h)
- [core/src/Graphics/Vulkan/VulkanDevice.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanDevice.h)
- [core/src/Graphics/Vulkan/VulkanDevice.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanDevice.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
