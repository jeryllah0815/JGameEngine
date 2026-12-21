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

# Material

Stores `MaterialProperties` with specular strength, shininess and normal strength. `GetProperties` returns a const reference. [[GraphicsContext]] creates the backend material using two textures.

[[VulkanMaterial]] supplies sampler descriptors. [[VulkanContext]] separately packs the scalar properties into fragment push constants. See [[Descriptors and Uniforms]] and [[DemoScene]].

## Source

- [core/src/Graphics/Material.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Material.h)
