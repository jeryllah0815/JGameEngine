---
type: concept
status: implemented
subsystem: graphics
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - graphics
  - concept
---

# Coordinate Conventions

The engine uses a right-handed view with a zero-to-one depth range. `Math::CreatePerspectiveZeroToOne` calls `glm::perspectiveRH_ZO`. [[Application]] uses the current scene texture aspect, a 45 degree vertical FOV, near 0.1 and far 10.

```mermaid
flowchart TD
    V[Local position] --> M[Model push constant]
    M --> W[World space]
    W --> View[Right handed view]
    View --> P[Projection with Vulkan Y correction]
    P --> Clip[Clip space]
    Clip --> NDC[Perspective divide]
    NDC --> Screen[Scene viewport]
```

[[VulkanContext]] negates `Projection[1][1]` in the uploaded copy of [[UniformBufferObject]]. A second flip in the camera would cancel this. The importer’s UV V flip in [[MeshLoader]] concerns texture coordinates separately.

[[PerspectiveCamera]] reads right, up and negative forward from rows of the view matrix. GLM indexes matrices as `[column][row]`. See [[Math and Coordinates]] and [[FreeCameraController]].

## Source

- [core/src/Math/MatrixFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Math/MatrixFunctions.h)
- [core/src/Graphics/PerspectiveCamera.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/PerspectiveCamera.h)
- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/assets/shaders/Light.glsl](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/assets/shaders/Light.glsl)
