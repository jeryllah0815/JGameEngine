---
type: data
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - data
---

# UniformBufferObject

`Core::UniformBufferObject` contains three `alignas(16) Math::Mat4` fields, in order: `Model`, `View`, and `Projection`. Each starts as the identity matrix. [[Math and Coordinates]] describes the GLM-backed types.

With the current default GLM configuration, the structure is 192 bytes, with matrix offsets 0, 64, and 128. `Basic.glsl` declares the same order in a `std140` uniform block at set 0, binding 0. Recheck layout if changing types or GLM alignment configuration.

[[VulkanContext]] fills the matrices after waiting for the selected frame fence. [[VulkanFrameResource]] uploads them to its own host-visible, host-coherent [[VulkanBuffer]], and its descriptor set references that buffer. [[VulkanPipeline]] declares the binding visible to the vertex shader.

The shader computes `Projection * View * Model * position`. See [[Descriptors and Uniforms]], [[Synchronization]], and [[Coordinate Conventions]].

## Source

- [`core/src/Graphics/UniformBufferObject.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/UniformBufferObject.h)
- [`core/assets/shaders/Basic.glsl`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/assets/shaders/Basic.glsl)
- [`core/src/Graphics/Vulkan/VulkanFrameResource.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
