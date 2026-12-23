---
type: system
status: implemented
subsystem: events
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - events
  - system
  - sdl
  - diagram
---

# Event System

`SDL_AppEvent` in `Editor.cpp` checks `SDL_IsMainThread()` first. A callback on another thread returns `SDL_APP_CONTINUE` immediately. Those events never reach [[Input]] or ImGui. The current path has no queue for forwarding them.

On the main thread, [[Application]] calls `BeginFrameIfNeeded`, starts the `HandleEvent` scope and passes the event to [[ImGuiLayer]] before translating it. During a left drag the layer skips a redundant move notification if a secondary viewport already has exactly the reported integer coordinates. Only the backend forwarding step is skipped. The viewport still decides when the camera can use input. See [[Detached Windows]] and [[Core Runtime]].

```mermaid
flowchart TD
    SDL[SDL_AppEvent] --> Thread{Main thread?}
    Thread -->|No| Skip[SDL_APP_CONTINUE]
    Thread -->|Yes| Begin[Start frame if needed]
    Begin --> Layer{Redundant detached move?}
    Layer -->|No| UI[ImGui SDL backend]
    Layer -->|Yes| Switch{Application switch}
    UI --> Switch
    Switch -->|Key or button| State[Update pressed state]
    State --> Dispatch[Dispatch engine event]
    Switch -->|Motion| Delta[Position and accumulated delta]
    Switch -->|Focus lost| Clear[Reset pressed state]
    Clear --> Dispatch
    Switch -->|Main pixel resize| Resize[RequestResize]
    Switch -->|Quit or main close| Close[WindowClose]
    Close --> Dispatch
    Dispatch --> Listener[Active listeners in snapshot]
```

## Why the camera stops

[[FreeCameraController]] subscribes to right-button release, Escape and lost focus through [[EventDispatcher]]. Changing the target [[WindowHandle]] also releases capture. [[ViewportPanel]] checks hover on the image itself, text input and open popups. A hidden panel clears its transient state.

A close request for a detached window still reaches ImGui. The main-window ID check keeps the application running. Only a main close or `SDL_EVENT_QUIT` dispatches `WindowClose`. A main pixel size change queues [[Swapchain Recreation]]. See [[Events]] for the typed notifications and [[Editor and Docking]] for the update order.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Graphics/FreeCameraController.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/FreeCameraController.h)
- [core/src/Graphics/FreeCameraController.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/FreeCameraController.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
- [core/src/Events/EventDispatcher.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Events/EventDispatcher.h)
- [core/src/Events/EventDispatcher.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Events/EventDispatcher.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
