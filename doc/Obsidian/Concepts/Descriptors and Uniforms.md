---
type: concept
status: implemented
subsystem: graphics
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - graphics
  - concept
---

# Descriptors and Uniforms

The scene pipeline uses two descriptor sets and two push-constant ranges. An ImGui image ID belongs to a separate backend pipeline.

```mermaid
flowchart LR
    Camera[RenderFrameData] --> UBO[Frame UBO]
    UBO --> S0[Set 0 binding 0]
    S0 --> VS[Vertex stage]
    S0 --> FS[Fragment stage]
    D[DrawCommand] --> Model[Model at byte 0]
    Model --> VS
    D --> Mat[Material]
    Mat --> S1[Set 1 bindings 0 and 1]
    Mat --> Params[Surface parameters at byte 64]
    S1 --> FS
    Params --> FS
    VS -->|Interpolated attributes| FS
```

| Binding or range | Owner | Data |
| --- | --- | --- |
| Set 0, binding 0 | [[VulkanFrameResource]] | [[UniformBufferObject]] shared by scene draws |
| Set 1, binding 0 | [[VulkanMaterial]] | Color sampler |
| Set 1, binding 1 | [[VulkanMaterial]] | Normal sampler |
| Bytes 0–63 | [[DrawCommand]] | Vertex model matrix |
| Bytes 64–79 | [[Material]] | Fragment specular strength, shininess, normal strength, padding |

When changing a field, compare `Light.glsl` with [[VulkanPipeline]] layout creation and `VulkanContext::RecordScenePass`. Descriptor sets refer to resources whose lifetime is tracked separately. See [[Resource Ownership]].

## Source

- [core/src/Graphics/UniformBufferObject.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/UniformBufferObject.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanPipeline.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanMaterial.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanMaterial.h)
- [core/src/Graphics/Vulkan/VulkanMaterial.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanMaterial.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/assets/shaders/Light.glsl)
