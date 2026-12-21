---
type: class
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - class
---

# Shader

The common interface provides a virtual destructor and `GetName`. [[VulkanShader]] implements it and exposes backend-specific stage descriptions for [[VulkanPipeline]]. [[VulkanContext]] creates the concrete shader during offscreen setup. Pipeline binding happens inside scene recording.

See [[Descriptors and Uniforms]] and [[API Boundaries]].

## Source

- [core/src/Graphics/Shader.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Shader.h)
