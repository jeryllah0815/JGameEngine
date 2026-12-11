---
type: concept
status: implemented
subsystem: math
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - math
  - concept
---

# Coordinate Conventions

The current helpers and demo follow a right-handed convention, +Y up, with an unrotated camera looking along local -Z. Angles are passed in radians. GLM uses column-vector multiplication here:

```text
clipPosition = Projection * View * Model * objectPosition
```

```mermaid
flowchart LR
  Object[Object coordinates] -->|Model| World[World coordinates]
  World -->|View| Camera[Camera coordinates]
  Camera -->|Projection| Clip[Clip coordinates]
  Clip -->|Perspective divide| NDC[NDC]
  NDC -->|Viewport| Pixels[Framebuffer pixels]
```

[[Math and Coordinates]] explicitly calls GLM's right-handed look-at and zero-to-one-depth perspective functions. The demo camera sits at `(0,0,2)`, looks at the origin, and uses up `(0,1,0)`. Its vertical field of view is 45 degrees; near/far distances are 0.1 and 10.

[[VulkanContext]] derives aspect ratio from the current swapchain extent every rendered frame. It negates projection element `[1][1]` for its positive-height Vulkan viewport. [[VulkanPipeline]] uses counter-clockwise front faces with this setup. Changing the Y strategy also changes the winding analysis; avoid applying the same flip twice.

Right-handed world math is independent of the chosen graphics API. Vulkan and Direct3D both use a 0..1 projection depth range; a future Direct3D backend can preserve this world convention. Storage layout, shader multiplication order, viewport orientation, and front-face configuration must agree within each backend. See [[API Boundaries]].

[[UniformBufferObject]] transports the matrices to the shader, where model acts first, then view, then projection.

## Source

- [`core/src/Math/MatrixFunctions.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Math/MatrixFunctions.h)
- [`core/src/Graphics/Vulkan/VulkanContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [`core/src/Graphics/Vulkan/VulkanPipeline.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [`core/assets/shaders/Basic.glsl`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/assets/shaders/Basic.glsl)
