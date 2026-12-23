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

# Shader

The common interface provides a virtual destructor and `GetName`. [[VulkanShader]] implements it and exposes backend-specific stage descriptions for [[VulkanPipeline]]. [[VulkanContext]] creates the concrete shader during offscreen setup. Pipeline binding happens inside scene recording.

See [[Descriptors and Uniforms]] and [[API Boundaries]].

## Source

- [core/src/Graphics/Shader.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Shader.h)
