---
type: class
status: implemented
subsystem: runtime
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - runtime
  - class
  - sdl
---

# Application

`Core::Application` owns process-level state for a single running application. Constructing it initializes [[Logger]]. `Init` creates the runtime and calls `OnInit`. The SDL entry points forward individual events to `HandleEvent`, iterations to `Tick` and final cleanup to `Shutdown`. `IsRunning` determines the callback result. See [[Application Lifecycle]].

| Extension point | Editor responsibility |
| --- | --- |
| `OnInit` | Create scene and panel owners after UI initialization |
| `OnImGuiRender` | Build the menu, dockspace and camera input intent |
| `OnUpdate` | Update scene transforms after controller movement |
| `GetDrawCommands` | Return a borrowed span valid through submission |
| `OnShutdown` | Release scene and panels while the backend is alive |

The base hook returns an empty draw span. [[EditorApplication]] supplies content. [[Core Runtime]] shows how a visible secondary window keeps the editor ticking. [[Event System]] covers SDL routing.

`BeginFrameIfNeeded` clears input deltas and opens [[CPU Profiling]] once per frame. `Tick` ends the recording after `DrawFrame`. A hidden tick or shutdown cancels the internal frame. See [[ProfileRecorder]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
