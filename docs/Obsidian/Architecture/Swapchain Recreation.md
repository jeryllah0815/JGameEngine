---
type: diagram
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagram
  - rendering
---

# Swapchain Recreation

[[Application]] requests a deferred resize through [[GraphicsContext]] when SDL reports a pixel-size change. [[VulkanContext]] also sets the rebuild flag when acquisition or presentation reports an out-of-date/suboptimal surface. It performs recreation at the start of a later [[Vulkan Frame Flow]].

```mermaid
flowchart TD
    Request["RecreateSwapchain"] --> Size{"Not minimized and drawable size nonzero?"}
    Size -->|No| Later["Return false; keep rebuild pending"]
    Size -->|Yes| Idle["vkDeviceWaitIdle"]
    Idle --> Reset["Reset command buffers in both frame slots"]
    Reset --> Save["Save old color format"]
    Save --> FB["Destroy all VulkanFramebuffer wrappers"]
    FB --> Old["VulkanSwapChain::Shutdown"]
    Old --> New["VulkanSwapChain::Init"]
    New --> Format{"Color format changed?"}
    Format -->|Yes| Pipeline["Shutdown and recreate VulkanPipeline"]
    Format -->|No| Keep["Reuse existing pipeline and render pass"]
    Pipeline --> Rebuild["Create framebuffer for every new image view"]
    Keep --> Rebuild
    Rebuild --> Clear["Clear rebuild flag and return true"]
```

The caller continues rendering in the same `SwapBuffers()` invocation when recreation succeeds. If minimized or zero-sized, rendering is deferred.

## What changes and what survives

| Recreated or reset | Retained |
|---|---|
| Swapchain, image views, per-image render-finished semaphores | Two [[VulkanFrameResource]] instances and their fences/acquire semaphores |
| [[VulkanFramebuffer]] instances | Per-frame uniform buffers and descriptor pools/sets |
| Both command buffers are reset | Shared vertex/index [[VulkanBuffer]] resources |
| [[VulkanPipeline]] only if color format changes | Device, instance, surface, demo timer |

The swapchain supplies its images; the engine destroys views and the swapchain rather than separately freeing each image. [[VulkanSwapChain]] receives the existing [[VulkanDevice]] and [[Window]] dependencies again during initialization.

Dynamic viewport/scissor state means an extent change alone does not require pipeline recreation. Recompiling shaders and rebuilding the pipeline only on a format change avoids that work during ordinary resizing. New projection matrices use the current extent each rendered frame; see [[Coordinate Conventions]].

## Lifetime constraints

All in-flight GPU work is finished before resetting command buffers or retiring image-dependent objects. Framebuffers are destroyed before their image views and before a replaced render pass. Existing frame descriptors remain structurally compatible when the rebuilt pipeline uses the same binding layout; this implementation keeps that layout fixed.

This is a coarse device-idle recreation strategy. See [[Resource Ownership]] and [[Synchronization]] for the current lifetime boundaries.

## Sources

- [`core/src/Core/Application.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanSwapChain.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanSwapChain.cpp)
- [`core/src/Graphics/Vulkan/VulkanPipeline.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
