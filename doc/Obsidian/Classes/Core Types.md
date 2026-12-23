---
type: class
status: implemented
subsystem: runtime
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - runtime
  - class
---

# Core Types

`Core/base.h` supplies small ownership helpers and includes the library visibility macro from `Core/Export.h` used throughout the engine.

| Name | Meaning |
|---|---|
| `Unique<T>` | Alias of `std::unique_ptr<T>`. |
| `CreateUnique<T>(args...)` | Forwards to `std::make_unique`. |
| `Shared<T>` | Alias of `std::shared_ptr<T>`. |
| `CreateShared<T>(args...)` | Forwards to `std::make_shared`. |
| `CORE_API` | DLL export/import on Windows, default visibility attribute elsewhere. |

[[Application]] owns its [[Window]], [[EventDispatcher]], and [[GraphicsContext]] with `Unique<T>`. [[EventDispatcher]] uses `Shared<T>` for listener records so snapshots can keep removed callbacks alive until dispatch finishes. These aliases retain the standard smart pointers' ownership semantics.

Other small runtime types include `CommandLineArgs` in `Application.h`, `WindowProps` in `Window.h`, and the numeric key/mouse codes used by [[Input]]. `CommandLineArgs` borrows the process's argument pointers and does not bounds-check `operator[]`.

`base.h` also includes [[Assertions]] and [[Logger]]. [[Math and Coordinates]] documents GLM aliases separately. See [[Resource Ownership]] for the difference between owned wrappers and borrowed Vulkan/device/window handles.

## Source

- [core/src/Core/base.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/base.h)
- [core/src/Core/Export.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Export.h)
- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Core/Window.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Window.h)
- [core/src/Core/Window.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Window.cpp)
