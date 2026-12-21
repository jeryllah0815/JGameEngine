---
type: system
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - system
---

# Asset Pipeline

[[DemoScene]] loads the horse once. Two [[DrawCommand]] values pair that mesh with separate materials and model matrices. The importer, GPU factory and editor each handle a different stage.

```mermaid
classDiagram
    DemoScene *-- Mesh
    DemoScene *-- "2" Texture2D
    DemoScene *-- "2" Material
    DemoScene *-- "2" DrawCommand
    DrawCommand ..> Mesh : Geometry
    DrawCommand ..> Material : Surface
    Mesh <|-- VulkanMesh
    Material <|-- VulkanMaterial
    Texture2D <|-- VulkanTexture2D
    VulkanMesh *-- "2" VulkanBuffer
    VulkanMaterial ..> VulkanTexture2D : sampled views
    VulkanTexture2D *-- VulkanImage
```

## From disk to shading

1. [[MeshLoader]] reads OBJ faces and requires valid normals. [[MeshProcessing]] computes MikkTSpace tangents, splitting corners when tangents differ. [[MeshData]] carries the resulting [[Vertex]] and index arrays.
2. [[ImageLoader]] decodes `Horse.tga` and `Horse_NP.tga` to RGBA8. Use sRGB for base color and linear sampling for normal data.
3. [[GraphicsContext]] creates a [[Mesh]], two [[Texture2D]] instances and two [[Material]] instances. [[Buffer Upload Flow]] and [[Texture Upload]] describe the transfers.
4. [[VulkanContext]] binds a material for each draw and pushes the model and surface parameters. [[Descriptors and Uniforms]] maps those values to `Light.glsl`.

For mirrored highlights inspect the imported V coordinate, tangent sign and normal map color space before changing light strength.

## Source

- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/DemoScene.cpp)
- [core/src/Graphics/MeshLoader.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/MeshLoader.h)
- [core/src/Graphics/MeshLoader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/MeshLoader.cpp)
- [core/src/Graphics/MeshProcessing.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/MeshProcessing.h)
- [core/src/Graphics/MeshProcessing.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/MeshProcessing.cpp)
- [core/src/Graphics/ImageLoader.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/ImageLoader.h)
- [core/src/Graphics/ImageLoader.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/ImageLoader.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/assets/shaders/Light.glsl)
