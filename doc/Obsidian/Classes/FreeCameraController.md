---
type: class
status: implemented
subsystem: runtime
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - runtime
  - class
---

# FreeCameraController

[[ViewportPanel]] supplies intent through [[Application]]. `StartMouseLook` enables relative mode on a focused [[WindowHandle]]. The controller subscribes to release, Escape and focus loss through [[EventDispatcher]]. Its destructor removes the subscriptions and releases capture.

`UpdateLook` derives yaw and pitch from [[PerspectiveCamera]] forward and applies the accumulated [[Input]] delta. Movement uses camera forward/right for W/S and A/D, world up for E/Q, and a normalized direction scaled by speed and elapsed seconds. Switching input windows ends capture first.

See [[Coordinate Conventions]] and [[Event System]].

## Source

- [core/src/Graphics/FreeCameraController.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/FreeCameraController.h)
- [core/src/Graphics/FreeCameraController.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/FreeCameraController.cpp)
