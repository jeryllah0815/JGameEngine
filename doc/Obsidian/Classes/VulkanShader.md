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

# VulkanShader

Implements [[Shader]]. The constructor derives a name from the file stem, reads the combined GLSL file, separates `#type` stages in `PreProcess` and calls `CompileSPIRV`. Shaderc compiles the stages at runtime. There is no persistent binary cache.

`CreateShaderModules` builds the modules used by `GetShaderStages`. [[VulkanPipeline]] consumes these descriptions during pipeline creation. The shader owns and destroys the modules. For the active scene inspect `Light.glsl` and [[Descriptors and Uniforms]].

## Source

- [core/src/Graphics/Vulkan/VulkanShader.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanShader.h)
- [core/src/Graphics/Vulkan/VulkanShader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanShader.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/assets/shaders/Light.glsl)
