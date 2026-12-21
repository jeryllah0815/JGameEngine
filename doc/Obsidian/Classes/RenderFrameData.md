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

# RenderFrameData

[[Application]] fills view, projection and camera position from [[PerspectiveCamera]]. The struct supplies defaults for light direction, ambient strength, light color and intensity. All draws in the frame use these values.

[[VulkanContext]] converts them into the aligned [[UniformBufferObject]]. Model transforms belong to [[DrawCommand]]. See [[Descriptors and Uniforms]].

## Source

- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/RenderFrameData.h)
