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

# UniformBufferObject

The scene uses `std140` at set 0, binding 0. [[VulkanFrameResource]] owns the buffer and descriptor. [[VulkanContext]] packs [[RenderFrameData]] once per submitted frame.

| Byte offset | C++ member | GLSL meaning |
| --- | --- | --- |
| 0 | `View` | View matrix |
| 64 | `Projection` | Projection after Vulkan Y correction |
| 128 | `LightDirectionAmbient` | XYZ direction, W ambient |
| 144 | `LightIntensity` | GLSL `LightColorIntensity` stores RGB color and W intensity |
| 160 | `CameraPosition` | XYZ camera position, W padding |

The fields are aligned to 16 bytes. Both shader stages declare the same block. Check layout and field order together when extending it. See [[Descriptors and Uniforms]].

## Source

- [core/src/Graphics/UniformBufferObject.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/UniformBufferObject.h)
- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/RenderFrameData.h)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/assets/shaders/Light.glsl)
