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

# VulkanFramebuffer

Wraps `VkFramebuffer` and its extent. The constructor accepts a span of attachment views in render-pass order. The destructor releases the framebuffer handle. The view owners must outlive it.

[[VulkanRenderTarget]] supplies two or three scene views. [[VulkanContext]] supplies one presentation view per main image. See [[Framebuffer]], [[Offscreen Rendering]] and [[Resource Ownership]].

## Source

- [core/src/Graphics/Vulkan/VulkanFramebuffer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFramebuffer.h)
- [core/src/Graphics/Vulkan/VulkanFramebuffer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFramebuffer.cpp)
