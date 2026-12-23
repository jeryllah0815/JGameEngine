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

# Shader

The common interface provides a virtual destructor and `GetName`. [[VulkanShader]] implements it and exposes backend-specific stage descriptions for [[VulkanPipeline]]. [[VulkanContext]] creates the concrete shader during offscreen setup. Pipeline binding happens inside scene recording.

See [[Descriptors and Uniforms]] and [[API Boundaries]].

## Source

- [core/src/Graphics/Shader.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Shader.h)
