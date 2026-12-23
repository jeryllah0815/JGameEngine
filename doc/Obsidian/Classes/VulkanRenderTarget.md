---
type: class
status: implemented
subsystem: vulkan
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanRenderTarget

A frame slot’s scene attachments and framebuffer. The default color format is RGBA8 sRGB. [[VulkanDevice]] supplies depth format and sample count. The color texture remains single-sampled for ImGui. With MSAA enabled the pass resolves into it.

`GetFramebuffer` provides the scene destination. `GetColorTexture` exposes the sampled result. The [[VulkanFramebuffer]] member is declared last so it is released before its [[VulkanImage]] and [[VulkanTexture2D]] dependencies. During [[Scene Target Resize]], `CreateOffscreenTarget` replaces only the prepared slot’s target. The other slot can temporarily have a different size. See [[Offscreen Rendering]].

## Source

- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
