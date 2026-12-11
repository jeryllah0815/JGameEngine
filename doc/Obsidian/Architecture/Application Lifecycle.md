---
type: diagram
status: implemented
subsystem: core
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagram
  - core
---

# Application Lifecycle

[[Application]] coordinates [[Core Runtime]], [[Window]], [[EventDispatcher]], [[Input]], and [[GraphicsContext]]. The executable in `editor/src/Editor.cpp` currently launches this rendering demo; it is not yet a dockable editor.

```mermaid
flowchart TD
    Entry["Editor main: construct Application"] --> Init["Init logger and singleton during construction"]
    Init --> API["Application::Init: select Vulkan"]
    API --> SDL["Initialize SDL video"]
    SDL --> Dispatch["Create EventDispatcher"]
    Dispatch --> Win["Create SDL-backed Window"]
    Win --> Context["GraphicsContext::Create and Init"]
    Context --> Subscribe["Subscribe WindowClose handler"]
    Subscribe --> Run["Run: isRunning = true"]
    Run --> Min{"Window minimized?"}
    Min -->|Yes| Wait["Wait up to 100 ms for one SDL event and handle it"]
    Min -->|No| Poll["Drain SDL event queue"]
    Wait --> Poll
    Poll --> Running{"Still running?"}
    Running -->|No| Cleanup["Reset GraphicsContext"]
    Running -->|Yes| StillMin{"Still minimized?"}
    StillMin -->|Yes| Min
    StillMin -->|No| Draw["DrawFrame: GraphicsContext::SwapBuffers"]
    Draw --> Min
    Cleanup --> WindowCleanup["Reset Window"]
    WindowCleanup --> Quit["SDL_Quit"]
    Quit --> Delete["main deletes Application"]
```

Normal cleanup occurs at the end of `Run()`: GPU context first, SDL window second, then SDL itself. The application destructor clears the singleton pointer. This diagram describes the normal initialized run path; it does not claim comprehensive recovery from partial initialization failure.

## SDL event routes

```mermaid
flowchart LR
    SDL["SDL event"] --> App["Application::HandleEvent"]
    App -->|Keyboard or mouse button| State["Update Input state"]
    State --> Dispatch["Dispatch engine event"]
    App -->|Mouse motion| Position["Update Input position"]
    App -->|Pixel-size change| Resize["GraphicsContext::RequestResize"]
    App -->|Focus lost| Reset["Input::ResetPressedState"]
    Reset --> Lost["Dispatch WindowLostFocus"]
    App -->|Quit| Close["Dispatch WindowClose"]
    Close --> Stop["Close subscriber clears isRunning"]
```

The [[Event System]] dispatches keyboard/button/close/focus events synchronously. Mouse motion updates input position without dispatching a mouse-motion event in this code. Pixel-size changes call `RequestResize()` directly; no `WindowResize` event is dispatched on that route. Focus loss clears held input before subscribers receive the notification.

The selected concrete context is [[VulkanContext]]. Its per-frame work is detailed in [[Vulkan Frame Flow]], and deferred resizing in [[Swapchain Recreation]].

## Sources

- [`editor/src/Editor.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/editor/src/Editor.cpp)
- [`core/src/Core/Application.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- [`core/src/Core/Window.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Window.cpp)
