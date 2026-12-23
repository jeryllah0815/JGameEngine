---
type: class
status: implemented
subsystem: graphics
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - graphics
  - class
---

# Framebuffer

The shared interface exposes width, height and a virtual destructor. [[VulkanFramebuffer]] implements it for both scene and presentation. The backend constructs framebuffers with compatible views and render passes.

[[VulkanRenderTarget]] owns the offscreen attachments. [[VulkanSwapchain]] owns main image views. [[ViewportPanel]] only needs the resulting sampled texture. See [[Offscreen Rendering]].

## Source

- [core/src/Graphics/Framebuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Framebuffer.h)
