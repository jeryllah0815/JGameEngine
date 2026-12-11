---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanDevice

## Responsibility and interface

`Core::VulkanDevice` selects a physical device, creates the logical device, loads device entry points through volk, and exposes graphics/present queues. `Init(instance, surface)` borrows both handles; `Shutdown()` destroys the logical device and clears logical-device/queue handles. Public queries return the physical/logical device, queues, and `FindQueueFamilies(device)` results from [[Vulkan Structs]].

## Device selection

Suitability requires complete graphics and presentation queue families, `VK_KHR_swapchain`, and nonempty surface-format and presentation-mode lists queried through [[VulkanSwapChain]]. Suitable devices are scored: discrete 300, integrated 200, virtual 100, other types 0. A CPU/software implementation can therefore be selected when suitable. No optional physical-device features are enabled; geometry shaders are not required.

Queue creation deduplicates the graphics/present family indices and requests one queue per unique family. The priority value remains alive during `vkCreateDevice`.

## Ownership and use

[[VulkanContext]] owns this object and must destroy all resources using its logical device before calling `Shutdown()`. The destructor is defaulted; it does not perform shutdown automatically. Copying and moving are deleted. [[VulkanFrameResource]], [[VulkanBuffer]], [[VulkanPipeline]], and [[VulkanFramebuffer]] borrow the resulting logical-device handle rather than owning it. The graphics queue is also used by [[Vulkan Utility]] for synchronous staging uploads.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanDevice.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanDevice.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanDevice.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanDevice.cpp)).
