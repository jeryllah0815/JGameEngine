---
type: class
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - graphics
  - class
---

# Framebuffer

The shared interface exposes width, height and a virtual destructor. [[VulkanFramebuffer]] implements it for both scene and presentation. The backend constructs framebuffers with compatible views and render passes.

[[VulkanRenderTarget]] owns the offscreen attachments. [[VulkanSwapchain]] owns main image views. [[ViewportPanel]] only needs the resulting sampled texture. See [[Offscreen Rendering]].

## Source

- [core/src/Graphics/Framebuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Framebuffer.h)
