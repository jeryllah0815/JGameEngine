---
type: class
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - class
---

# Shader

`Core::Shader` is an abstract interface with virtual `Bind()`, `Unbind()`, and `GetName()`, a virtual destructor, and static `Create(filepath)` returning [[Core Types|Shared<Shader>]]. [[VulkanShader]] implements it.

## Factory dependency

The factory checks [[Renderer]] / [[RendererAPI]], obtains a [[VulkanDevice]] through `VulkanContext::GetDevice()`, and passes its logical device to the Vulkan shader constructor. An unsupported API or missing active device triggers [[Assertions]]. This is a remaining global dependency described in [[API Boundaries]].

The current draw path bypasses this factory: [[VulkanContext]] directly constructs a temporary `VulkanShader`, then initializes [[VulkanPipeline]]. Vulkan shader `Bind()` and `Unbind()` are no-ops; the actual command stream binds the graphics pipeline.

GLSL file parsing, shaderc compilation, and shader-module ownership belong to the concrete Vulkan class, not this interface. See [[Descriptors and Uniforms]] for the demo shader's input contract.

## Source

- [`core/src/Graphics/Shader.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Shader.h)
- [`core/src/Graphics/Shader.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Shader.cpp)
