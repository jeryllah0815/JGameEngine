---
type: system
status: implemented
subsystem: math
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - math
  - system
---

# Math and Coordinates

`Core::Math` exposes GLM-backed vector and matrix types plus named functions for view, projection, translation, scale, rotation, vector operations and trigonometry. [[PerspectiveCamera]] stores position and view separately.

For the demo, `translation * rotationY * scale * centerToOrigin` acts on column vectors from right to left. The offsets and scale in [[DemoScene]] are specific to the imported model. A new asset may need its own centering and size.

[[FreeCameraController]] uses normalized movement times speed and frame delta. Mouse deltas change yaw and pitch. [[Coordinate Conventions]] traces the projection through Vulkan and [[Vertex]] describes the tangent frame.

## Source

- [core/src/Math/Math.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Math/Math.h)
- [core/src/Math/MatrixFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Math/MatrixFunctions.h)
- [core/src/Math/VectorFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Math/VectorFunctions.h)
- [core/src/Math/TrigonometricFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Math/TrigonometricFunctions.h)
- [core/src/Graphics/PerspectiveCamera.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/PerspectiveCamera.h)
- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/DemoScene.cpp)
