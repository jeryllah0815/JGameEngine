---
type: data
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# Vulkan Structs

## Purpose

`VulkanStructs.h` defines two plain Vulkan support-data structures in `Core`. They own query results, not Vulkan object handles requiring explicit destruction.

## QueueFamilyIndices

`graphicsFamily` and `presentFamily` are `std::optional<uint32_t>`. `IsComplete()` returns true only when both are populated. [[VulkanDevice]] fills this structure while querying a candidate physical device against its presentation surface. It uses the indices to request unique queue families and retrieve queues.

[[VulkanSwapChain]] uses the same result to choose exclusive sharing when both roles use one family, or concurrent sharing when they differ. [[Vulkan Utility]] uses the graphics family to allocate its temporary command pool.

## SwapChainSupportDetails

The structure contains `VkSurfaceCapabilitiesKHR capabilities`, available `VkSurfaceFormatKHR` values, and available `VkPresentModeKHR` values. `VulkanSwapChain::QuerySwapChainSupport` populates it for a physical device and surface.

[[VulkanDevice]] checks nonempty formats and presentation modes as part of suitability. [[VulkanSwapChain]] then uses the capabilities and lists to choose image count, extent, surface format, and presentation mode. This separates query data from the selected [[Swapchain]] resources. The selected settings and actual image count belong to the swapchain instance rather than these temporary query records.

## Source

- Header: `core/src/Graphics/Vulkan/VulkanStructs.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanStructs.h)).
