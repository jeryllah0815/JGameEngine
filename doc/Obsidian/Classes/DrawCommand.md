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

# DrawCommand

A CPU description of one indexed draw. `Geometry` borrows a [[Mesh]], `Surface` borrows a [[Material]], and `Model` stores a matrix by value. [[DemoScene]] retains these records between frames.

[[VulkanContext]] binds the concrete mesh and material, pushes the transform and surface parameters, then calls `vkCmdDrawIndexed`. The recorded Vulkan commands live in [[VulkanCommandBuffer]].

## Source

- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/DrawCommand.h)
