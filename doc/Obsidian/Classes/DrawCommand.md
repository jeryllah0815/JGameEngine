---
type: class
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - graphics
  - class
---

# DrawCommand

A CPU description of one indexed draw. `Geometry` borrows a [[Mesh]], `Surface` borrows a [[Material]], and `Model` stores a matrix by value. [[DemoScene]] retains these records between frames.

[[VulkanContext]] binds the concrete mesh and material, pushes the transform and surface parameters, then calls `vkCmdDrawIndexed`. The recorded Vulkan commands live in [[VulkanCommandBuffer]].

The proposed [[Hybrid ECS]] would fill the same records after [[Scene Graph]] propagation. This keeps entity storage out of Vulkan command recording.

## Source

- [core/src/Graphics/DrawCommand.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/DrawCommand.h)
