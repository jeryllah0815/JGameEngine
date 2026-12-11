---
type: class
status: implemented
subsystem: core
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - class
  - core
  - input
---

# Input

`Core::Input` is a static snapshot of pressed keys, pressed mouse buttons, and the most recent mouse position. It does not poll SDL itself.

## Public interface

| Operation | Behavior |
|---|---|
| `IsKeyPressed(KeyCode)` | Reads the key array; out-of-range indices return false. |
| `IsMouseButtonPressed(MouseCode)` | Accepts button codes 1–5; unsupported values return false. |
| `GetMousePosition()` | Returns the stored `(x, y)` pair. |
| `UpdateKeyState`, `UpdateMouseButtonState` | Update valid entries and ignore out-of-range values. |
| `UpdateMousePosition` | Replaces the stored cursor position. |
| `ResetPressedState()` | Clears key/button arrays while preserving cursor position. |

## State conventions

Keys use `KeyCode` (`uint16_t`) and a `Key::Count == 512` array. Engine key values follow SDL-style scancodes, which describe physical key positions rather than typed text. Mouse buttons use `MouseCode` (`uint8_t`), with codes 1–5 mapped to array indices 0–4.

[[Application]] updates this state before dispatching corresponding [[Events]]. On focus loss it resets pressed state before dispatching `WindowLostFocus`, allowing listeners to observe the cleared state immediately.

The state is shared across the process and updated by the application thread; there is no synchronization for concurrent access. See [[Event System]] and [[Core Types]].

## Source

- `core/src/Core/Input.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Input.h)
- `core/src/Core/Input.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Input.cpp)
- `core/src/Core/KeyCodes.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/KeyCodes.h)
- `core/src/Core/MouseCodes.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/MouseCodes.h)
