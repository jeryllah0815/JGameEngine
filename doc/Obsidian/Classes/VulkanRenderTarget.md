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

# VulkanRenderTarget

A frame slot’s scene attachments and framebuffer. The default color format is RGBA8 sRGB. [[VulkanDevice]] supplies depth format and sample count. The color texture remains single-sampled for ImGui. With MSAA enabled the pass resolves into it.

`GetFramebuffer` provides the scene destination. `GetColorTexture` exposes the sampled result. The [[VulkanFramebuffer]] member is declared last so it is released before its [[VulkanImage]] and [[VulkanTexture2D]] dependencies. See [[Offscreen Rendering]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
