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

# VulkanDevice

Borrows instance and surface, selects the physical device and owns the logical device. Suitability requires complete queue indices, a **shared graphics and presentation family**, required device extensions including `VK_KHR_swapchain`, surface formats and present modes. [[VulkanContext]] verifies graphics-queue presentation again for platform windows.

`FindSupportedSampleCount` tries 4, 2 and 1 samples. `FindRenderTargetExtentLimit` accounts for framebuffer, viewport and image constraints used by [[VulkanRenderTarget]]. Sampler anisotropy defaults to 1. When supported, the requested 8 is capped by the device limit.

See [[Vulkan Structs]], [[VulkanSwapchain]] and [[VulkanTexture2D]].

## Source

- [core/src/Graphics/Vulkan/VulkanDevice.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanDevice.h)
- [core/src/Graphics/Vulkan/VulkanDevice.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanDevice.cpp)
