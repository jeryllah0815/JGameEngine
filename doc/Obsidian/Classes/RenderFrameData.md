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

# RenderFrameData

[[Application]] fills view, projection and camera position from [[PerspectiveCamera]]. The struct supplies defaults for light direction, ambient strength, light color and intensity. All draws in the frame use these values.

[[VulkanContext]] converts them into the aligned [[UniformBufferObject]]. Model transforms belong to [[DrawCommand]]. See [[Descriptors and Uniforms]].

## Source

- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/RenderFrameData.h)
