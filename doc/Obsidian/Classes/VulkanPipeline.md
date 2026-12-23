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

# VulkanPipeline

Owns the scene render pass, graphics pipeline, pipeline layout and descriptor set layouts. [[VulkanShader]] supplies stage creation information. [[Vertex]] defines five attributes. The rasterizer uses counter-clockwise front faces and back-face culling. Depth testing uses less-than.

The pipeline configures dynamic viewport and scissor. [[VulkanContext]] sets both to the target extent during recording. The final color layout applies to the resolve attachment when multisampling and to the direct color attachment otherwise.

See [[VulkanRenderTarget]], [[Descriptors and Uniforms]] and [[VulkanSwapchainRenderPass]] for the separate presentation path.

## Source

- [core/src/Graphics/Vulkan/VulkanPipeline.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanPipeline.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
