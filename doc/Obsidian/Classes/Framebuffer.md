---
type: class
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - class
---

# Framebuffer

The shared interface exposes width, height and a virtual destructor. [[VulkanFramebuffer]] implements it for both scene and presentation. The backend constructs framebuffers with compatible views and render passes.

[[VulkanRenderTarget]] owns the offscreen attachments. [[VulkanSwapchain]] owns main image views. [[ViewportPanel]] only needs the resulting sampled texture. See [[Offscreen Rendering]].

## Source

- [core/src/Graphics/Framebuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Framebuffer.h)
