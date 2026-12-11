---
type: concept
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - vulkan
  - concept
---

# Swapchain

The swapchain supplies presentation images. [[VulkanSwapChain]] owns its handle, image views, and per-image render-finished semaphores; it does not allocate or free the images as ordinary application-owned image memory.

[[VulkanContext]] creates one [[VulkanFramebuffer]] for each image view. Acquisition returns an `imageIndex` used to select the framebuffer and render-finished semaphore.

| Index | Valid resource family |
| --- | --- |
| `m_CurrentFrame` | Two [[VulkanFrameResource]] slots: fence, acquisition semaphore, commands, uniforms, descriptor set |
| `imageIndex` | Swapchain image, image view, framebuffer, render-finished semaphore |

These indices need not match, and their counts need not match. The swapchain's creation capabilities determine its image count.

A resize request marks the chain dirty; it does not recreate it inside the SDL event handler. `OUT_OF_DATE` acquisition skips submission. `SUBOPTIMAL` acquisition can finish that frame and request a rebuild. Presentation's out-of-date/suboptimal results also mark a rebuild.

[[Swapchain Recreation]] preserves frame resources, rebuilds presentation attachments, and rebuilds the pipeline only when the colour format changes. [[Planned VulkanImage]] will handle separately allocated images rather than taking ownership of these swapchain images.

## Source

- [`core/src/Graphics/Vulkan/VulkanSwapChain.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanSwapChain.cpp)
- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
