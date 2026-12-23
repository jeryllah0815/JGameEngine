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

# RenderFrameData

[[Application]] fills view, projection and camera position from [[PerspectiveCamera]]. The struct supplies defaults for light direction, ambient strength, light color and intensity. All draws in the frame use these values.

[[VulkanContext]] converts them into the aligned [[UniformBufferObject]]. Model transforms belong to [[DrawCommand]]. See [[Descriptors and Uniforms]].

## Source

- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/RenderFrameData.h)
