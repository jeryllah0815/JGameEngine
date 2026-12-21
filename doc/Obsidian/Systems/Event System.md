---
type: system
status: implemented
subsystem: events
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - events
  - system
---

# Event System

[[Application]] forwards every SDL event to [[ImGuiLayer]] before dispatching engine events. [[Input]] stores physical state. The viewport decides when camera movement is allowed.

```mermaid
flowchart TD
    SDL[SDL event] --> UI[ImGui SDL backend]
    UI --> Switch{Application switch}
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

A close request for a detached window still reaches ImGui. The main-window ID check prevents it from terminating the whole application. See [[Events]] for the typed notifications and [[Editor and Docking]] for the update order.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.cpp)
- [core/src/Graphics/FreeCameraController.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/FreeCameraController.h)
- [core/src/Graphics/FreeCameraController.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/FreeCameraController.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ViewportPanel.cpp)
- [core/src/Events/EventDispatcher.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Events/EventDispatcher.h)
- [core/src/Events/EventDispatcher.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Events/EventDispatcher.cpp)
