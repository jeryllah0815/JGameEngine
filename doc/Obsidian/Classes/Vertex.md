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

# Vertex

`Core::Vertex` contains `float Position[2]` and `float Color[3]`. There are no normals, texture coordinates, or third position component yet.

[[VulkanContext]] defines four demo vertices and six `uint16_t` indices. [[VulkanPipeline]] describes binding 0 with stride `sizeof(Vertex)`, location 0 as `R32G32_SFLOAT` at `offsetof(Vertex, Position)`, and location 1 as `R32G32B32_SFLOAT` at `offsetof(Vertex, Color)`.

`Basic.glsl` agrees with this layout: `vec2` position at location 0 and `vec3` colour at location 1. It promotes the position to `vec4(inPosition, 0, 1)` before applying [[UniformBufferObject]] matrices.

[[Buffer Upload Flow]] explains device-local vertex/index storage. Adding UVs or 3D positions requires updating the C++ structure, pipeline attributes, and shader inputs together; see [[Rendering Roadmap]].

## Source

- [`core/src/Graphics/Vertex.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vertex.h)
- [`core/src/Graphics/Vulkan/VulkanPipeline.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [`core/assets/shaders/Basic.glsl`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/assets/shaders/Basic.glsl)
