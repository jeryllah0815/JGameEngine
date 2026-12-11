---
type: concept
status: implemented
subsystem: core
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - concept
  - core
---

# Core Types

`Core/base.h` supplies small ownership helpers and the library visibility macro used throughout the engine.

| Name | Meaning |
|---|---|
| `Unique<T>` | Alias of `std::unique_ptr<T>`. |
| `CreateUnique<T>(args...)` | Forwards to `std::make_unique`. |
| `Shared<T>` | Alias of `std::shared_ptr<T>`. |
| `CreateShared<T>(args...)` | Forwards to `std::make_shared`. |
| `CORE_API` | DLL export/import on Windows, default visibility attribute elsewhere. |

[[Application]] owns its [[Window]], [[EventDispatcher]], and [[GraphicsContext]] with `Unique<T>`. [[EventDispatcher]] uses `Shared<T>` for listener records so snapshots can keep removed callbacks alive until dispatch finishes. These aliases retain the standard smart pointers' ownership semantics.

Other small runtime types include `CommandLineArgs` in `Application.h`, `WindowProps` in `Window.h`, and the numeric key/mouse codes used by [[Input]]. `CommandLineArgs` borrows the process's argument pointers and does not bounds-check `operator[]`.

`base.h` also includes [[Assertions]] and [[Logger]]. It is not a container for all engine or math types; [[Math and Coordinates]] documents GLM aliases separately. See [[Resource Ownership]] for the difference between owned wrappers and borrowed Vulkan/device/window handles.

## Source

- `core/src/Core/base.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/base.h)
- `core/src/Core/Application.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.h)
- `core/src/Core/Window.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Window.h)
- `core/src/Core/KeyCodes.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/KeyCodes.h)
- `core/src/Core/MouseCodes.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/MouseCodes.h)
