---
type: concept
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - concept
---

# Swapchain

The surface presents a rotating set of images. [[VulkanSwapchain]] owns the swapchain handle, views and render-finished semaphores. The presentation engine supplies the images. [[VulkanContext]] creates compatible framebuffers separately.

- Prefer BGRA8 sRGB with nonlinear sRGB color space, falling back to the first offered format.
- Prefer mailbox presentation and fall back to FIFO.
- Request minimum plus one image, capped by a nonzero maximum. Use the actual returned count for per-image allocations.
- Use the surface extent when fixed. Otherwise query the window in drawable pixels and respect surface constraints.

See [[Vulkan Structs]], [[Synchronization]] and [[Swapchain Recreation]]. The offscreen color texture in [[ViewportPanel]] has its own dimensions.

## Source

- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
