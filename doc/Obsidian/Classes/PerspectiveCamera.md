---
type: class
status: implemented
subsystem: math
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - math
  - class
---

# PerspectiveCamera

`SetView` stores the position and builds a right-handed look-at matrix. `GetRight`, `GetUp` and `GetForward` expose the basis to [[FreeCameraController]]. Keep view-matrix indexing inside the camera.

`SetPerspective` checks vertical FOV, positive aspect and valid near/far distances before constructing a zero-to-one projection. [[Application]] supplies the scene texture aspect each frame. [[VulkanContext]] adjusts the uploaded projection for Vulkan. See [[Coordinate Conventions]].

## Source

- [core/src/Graphics/PerspectiveCamera.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/PerspectiveCamera.h)
