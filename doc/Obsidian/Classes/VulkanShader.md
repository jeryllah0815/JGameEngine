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

# VulkanShader

Implements [[Shader]]. The constructor derives a name from the file stem, reads the combined GLSL file, separates `#type` stages in `PreProcess` and calls `CompileSPIRV`. Shaderc compiles the stages at runtime. There is no persistent binary cache.

`CreateShaderModules` builds the modules used by `GetShaderStages`. [[VulkanPipeline]] consumes these descriptions during pipeline creation. The shader owns and destroys the modules. For the active scene inspect `Light.glsl` and [[Descriptors and Uniforms]].

## Source

- [core/src/Graphics/Vulkan/VulkanShader.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanShader.h)
- [core/src/Graphics/Vulkan/VulkanShader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanShader.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/assets/shaders/Light.glsl)
