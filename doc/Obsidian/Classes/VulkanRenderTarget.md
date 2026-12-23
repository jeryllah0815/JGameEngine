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

# VulkanRenderTarget

A frame slot’s scene attachments and framebuffer. The default color format is RGBA8 sRGB. [[VulkanDevice]] supplies depth format and sample count. The color texture remains single-sampled for ImGui. With MSAA enabled the pass resolves into it.

`GetFramebuffer` provides the scene destination. `GetColorTexture` exposes the sampled result. The [[VulkanFramebuffer]] member is declared last so it is released before its [[VulkanImage]] and [[VulkanTexture2D]] dependencies. See [[Offscreen Rendering]] and [[Swapchain Recreation]].

## Source

- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
