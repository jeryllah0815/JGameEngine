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

# VulkanTexture2D

Combines a [[VulkanImage]] with a sampler. `Create` selects RGBA8 sRGB for color and RGBA8 UNORM for linear data. The local upload helper builds mip levels. `CreateColorAttachment` allocates a sampled render destination for [[VulkanRenderTarget]].

The image view and sampler feed [[VulkanMaterial]]. [[VulkanImGuiRenderer]] caches its registrations by image view. Remove registrations before releasing a resized target. See [[Texture2D]] and [[Texture Upload]].

## Source

- [core/src/Graphics/Vulkan/VulkanTexture2D.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanTexture2D.h)
- [core/src/Graphics/Vulkan/VulkanTexture2D.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanTexture2D.cpp)
