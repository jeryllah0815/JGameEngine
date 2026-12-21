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

# Vertex

The interleaved scene vertex carries floating-point arrays. [[VulkanPipeline]] describes these attributes to `Light.glsl`.

| Location | Field | Components |
| --- | --- | --- |
| 0 | Position | XYZ |
| 1 | Color | RGB |
| 2 | TexCoord | UV |
| 3 | Normal | XYZ |
| 4 | Tangent | XYZ plus handedness |

[[MeshProcessing]] generates tangents for the sampled normal map. Preserve offsets and stride across the CPU structure, Vulkan input descriptions and shader declarations. See [[MeshData]] and [[Asset Pipeline]].

## Source

- [core/src/Graphics/Vertex.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vertex.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanPipeline.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/assets/shaders/Light.glsl)
