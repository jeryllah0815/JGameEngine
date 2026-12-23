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

# VulkanMaterial

One [[Material]] implementation owns a pool and descriptor set for base color and normal textures. Their views and samplers are borrowed. [[DemoScene]] keeps the textures alive for both materials.

[[VulkanContext]] binds set 1 and pushes the scalar properties separately. Destroy the pool before releasing referenced textures after GPU completion. See [[Descriptors and Uniforms]] and [[VulkanTexture2D]].

## Source

- [core/src/Graphics/Vulkan/VulkanMaterial.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanMaterial.h)
- [core/src/Graphics/Vulkan/VulkanMaterial.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanMaterial.cpp)
