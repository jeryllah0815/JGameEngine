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

# DrawCommand

A CPU description of one indexed draw. `Geometry` borrows a [[Mesh]], `Surface` borrows a [[Material]], and `Model` stores a matrix by value. [[DemoScene]] retains these records between frames.

[[VulkanContext]] binds the concrete mesh and material, pushes the transform and surface parameters, then calls `vkCmdDrawIndexed`. The recorded Vulkan commands live in [[VulkanCommandBuffer]].

## Source

- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/DrawCommand.h)
