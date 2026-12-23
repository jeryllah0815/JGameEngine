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

- [core/src/Graphics/UniformBufferObject.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/UniformBufferObject.h)
- [core/src/Graphics/RenderFrameData.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/RenderFrameData.h)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/assets/shaders/Light.glsl)
