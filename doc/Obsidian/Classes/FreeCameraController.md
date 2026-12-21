---
type: class
status: implemented
subsystem: runtime
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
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

- [core/src/Graphics/FreeCameraController.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/FreeCameraController.h)
- [core/src/Graphics/FreeCameraController.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/FreeCameraController.cpp)
