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

# Material

Stores `MaterialProperties` with specular strength, shininess and normal strength. `GetProperties` returns a const reference. [[GraphicsContext]] creates the backend material using two textures.

[[VulkanMaterial]] supplies sampler descriptors. [[VulkanContext]] separately packs the scalar properties into fragment push constants. See [[Descriptors and Uniforms]] and [[DemoScene]].

## Source

- [core/src/Graphics/Material.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Material.h)
