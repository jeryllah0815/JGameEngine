---
type: class
status: implemented
subsystem: events
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - events
  - class
---

# Input

Shared arrays hold key scancodes and five mouse buttons. [[Application]] updates them before dispatching the corresponding [[Events]]. Button codes 1–5 map to slots 0–4. Queries reject invalid codes.

`BeginFrame` clears relative motion. Each SDL motion event replaces absolute position and accumulates a delta. `ResetPressedState` clears buttons, keys and delta on focus loss. A capture change also resets delta to avoid a one-frame jump.

[[FreeCameraController]] reads this state only while its target has focus and input is enabled. See [[Event System]].

## Source

- [core/src/Core/Input.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Input.h)
- [core/src/Core/Input.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Input.cpp)
- [core/src/Core/KeyCodes.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/KeyCodes.h)
- [core/src/Core/MouseCodes.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/MouseCodes.h)
