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

# VulkanImage

Owns image, memory and image view. The constructor receives extent, format, usage, aspect, mip count and samples. [[VulkanRenderTarget]] uses this wrapper for depth and optional multisample color. [[VulkanTexture2D]] uses it for sampled images.

`TransitionLayout` records a barrier with explicit old and new layouts. `GenerateMipmaps` checks blit and linear-filter support for multiple levels, blits progressively smaller images, and makes each level shader readable. Different levels can have different layouts during generation.

See [[Texture Upload]], [[Vulkan Utility]] and [[Resource Ownership]].

## Source

- [core/src/Graphics/Vulkan/VulkanImage.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanImage.h)
- [core/src/Graphics/Vulkan/VulkanImage.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanImage.cpp)
