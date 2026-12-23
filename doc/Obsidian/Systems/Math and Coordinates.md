---
type: system
status: implemented
subsystem: math
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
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

- [core/src/Math/Math.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Math/Math.h)
- [core/src/Math/MatrixFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Math/MatrixFunctions.h)
- [core/src/Math/VectorFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Math/VectorFunctions.h)
- [core/src/Math/TrigonometricFunctions.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Math/TrigonometricFunctions.h)
- [core/src/Graphics/PerspectiveCamera.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/PerspectiveCamera.h)
- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
