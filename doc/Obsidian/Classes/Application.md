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

# Application

`Core::Application` owns process-level state for a single running application. Constructing it initializes [[Logger]]. `Init` creates the runtime and calls `OnInit`. `Run` owns event processing, frame timing and shutdown. See [[Application Lifecycle]].

| Extension point | Editor responsibility |
| --- | --- |
| `OnInit` | Create scene and panel owners after UI initialization |
| `OnImGuiRender` | Build the menu, dockspace and camera input intent |
| `OnUpdate` | Update scene transforms after controller movement |
| `GetDrawCommands` | Return a borrowed span valid through submission |
| `OnShutdown` | Release scene and panels while the backend is alive |

The base hook returns an empty draw span. [[EditorApplication]] supplies content. [[Core Runtime]] shows how a visible secondary window keeps the loop running. [[Event System]] covers SDL routing.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.cpp)
