---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanShader

## Responsibility and interface

`Core::VulkanShader` implements [[Shader]]. Its constructor borrows a logical-device handle and loads a single text file; `GetName()` returns the filename stem and `GetShaderStages()` exposes Vulkan stage descriptions to [[VulkanPipeline]]. `Bind()` and `Unbind()` are currently empty because actual execution binds a graphics pipeline in command recording. The destructor destroys owned `VkShaderModule` handles. Copying and moving are deleted.

## Source processing

The file is split using `#type` markers. Supported names are `vertex`, `fragment`, and `pixel` (fragment alias). Processing rejects a missing marker, an incomplete declaration, an unknown/duplicate stage, empty stage bodies, and missing vertex or fragment stages. File-open, read, and empty-file failures use [[Assertions]].

shaderc compiles both stages for Vulkan 1.0 with performance optimization. SPIR-V words are used to create shader modules and `main` entry-point descriptions. The method named `CompileOrCacheSPIRV` recompiles; it does not currently cache binaries. The parser uses substring searches, so it is not a full GLSL-aware lexer.

## Lifetime

[[VulkanContext]] constructs a shader locally while creating the pipeline, then releases it after pipeline creation. This is valid because the pipeline no longer requires live shader modules. The demo's `Basic.glsl` multiplies projection, view, model, and position, reading the binding described in [[Descriptors and Uniforms]].

## Source

- Header: `core/src/Graphics/Vulkan/VulkanShader.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanShader.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanShader.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanShader.cpp)).
