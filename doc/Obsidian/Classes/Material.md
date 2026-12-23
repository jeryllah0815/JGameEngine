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

# Material

Stores `MaterialProperties` with specular strength, shininess and normal strength. `GetProperties` returns a const reference. [[GraphicsContext]] creates the backend material using two textures.

[[VulkanMaterial]] supplies sampler descriptors. [[VulkanContext]] separately packs the scalar properties into fragment push constants. See [[Descriptors and Uniforms]] and [[DemoScene]].

## Source

- [core/src/Graphics/Material.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Material.h)
