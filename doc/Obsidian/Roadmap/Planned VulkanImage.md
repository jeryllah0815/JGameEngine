---
type: design
status: planned
subsystem: roadmap
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - roadmap
  - design
---

# Planned VulkanImage

> [!warning] Planned, not implemented
> There is no `VulkanImage.h` or `VulkanImage.cpp` in the documented `e66743d` tree. This note records the proposed next component, not a source-code API reference.

## Proposed responsibility

Own one application-allocated `VkImage`, its `VkDeviceMemory`, and a `VkImageView`, borrowing the logical device. The initial scope is a 2D image with one mip level, one array layer, one sample, optimal tiling, and device-local memory. Width, height, format, usage, and aspect are explicit inputs.

Construction would create the image, query allocation requirements, allocate a suitable memory type, bind memory, and create a view. Cleanup would destroy the view, image, then allocation. Copy/move should be disabled until safe move semantics are deliberately implemented, following [[VulkanBuffer]].

```mermaid
flowchart LR
  Image["Planned VulkanImage"] --> Allocation["VkImage and VkDeviceMemory"]
  Image --> View[VkImageView]
  Device["Borrowed logical device"] -.-> Image
  Upload["Future staging upload"] -.-> Allocation
```

File decoding, image layout transitions, staging copies, and sampling are additional responsibilities to design around this storage wrapper. [[Staging Uploads]] and [[Vulkan Utility]] currently implement buffer transfers only. No existing class uploads image pixels or samples a texture.

Swapchain images remain owned by the presentation system described in [[Swapchain]] and [[VulkanSwapChain]]. This class must not free their image memory. A generic texture API and offscreen rendering design belong to later [[API Boundaries]] work on the [[Rendering Roadmap]].
