---
type: class
status: implemented
subsystem: vulkan
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - vulkan
  - reference
---

# VulkanPipeline

## Responsibility and interface

`Core::VulkanPipeline::Init(device, colorFormat, shaders)` builds the graphics pipeline and owns its pipeline layout, descriptor-set layout, and render pass. It borrows the device and consumes stage descriptions from [[VulkanShader]] during creation. Shader modules need not remain alive afterward. Getters expose those handles for [[VulkanContext]], [[VulkanFrameResource]], and [[VulkanFramebuffer]]. `Shutdown()` destroys owned handles and clears them; the default destructor does not call it. Copying and moving are deleted.

## Current shader contract

Set 0 contains binding 0: one uniform-buffer descriptor visible to the vertex stage. Frame resources allocate compatible sets for [[UniformBufferObject]]; see [[Descriptors and Uniforms]]. Vertex binding 0 uses [[Vertex]] stride with position at location 0 (`R32G32_SFLOAT`) and color at location 1 (`R32G32B32_SFLOAT`).

The pipeline uses triangle lists, back-face culling, counter-clockwise front faces, one sample, no color blending, and dynamic viewport/scissor. The render pass clears/stores one color attachment, transitions it from undefined layout to presentation layout, and declares a color-output dependency. There is no depth attachment or enabled depth-testing path.

## Recreation

[[Swapchain Recreation]] rebuilds the pipeline only when the swapchain format changes; extent changes are supplied dynamically. [[Coordinate Conventions]] explains the projection Y adjustment paired with this winding configuration. Multiple materials, texture bindings, and configurable pipeline descriptions remain future extensions in [[Rendering Roadmap]].

## Source

- Header: `core/src/Graphics/Vulkan/VulkanPipeline.h` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.h)).
- Implementation: `core/src/Graphics/Vulkan/VulkanPipeline.cpp` ([pinned source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.cpp)).
