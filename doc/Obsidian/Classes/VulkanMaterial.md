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

# VulkanMaterial

One [[Material]] implementation owns a pool and descriptor set for base color and normal textures. Their views and samplers are borrowed. [[DemoScene]] keeps the textures alive for both materials.

[[VulkanContext]] binds set 1 and pushes the scalar properties separately. Destroy the pool before releasing referenced textures after GPU completion. See [[Descriptors and Uniforms]] and [[VulkanTexture2D]].

## Source

- [core/src/Graphics/Vulkan/VulkanMaterial.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanMaterial.h)
- [core/src/Graphics/Vulkan/VulkanMaterial.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanMaterial.cpp)
