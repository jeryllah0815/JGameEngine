---
type: architecture
status: implemented
subsystem: architecture
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - architecture
  - diagram
  - sdl
---

# Application Lifecycle

SDL3 drives the editor through four callbacks in `editor/src/Editor.cpp`. Defining `SDL_MAIN_USE_CALLBACKS` before including `SDL3/SDL_main.h` gives SDL control over when to deliver an event or request a tick. [[Application]] owns the work inside each callback.

```mermaid
sequenceDiagram
    participant S as SDL3
    participant E as Editor.cpp
    participant A as Application
    participant G as GraphicsContext
    S->>E: SDL_AppInit
    E->>A: Construct EditorApplication and call Init
    A->>G: Init with the main window
    A->>A: Create ImGuiLayer
    A->>G: InitUI
    A->>A: Create controller and call OnInit
    E-->>S: Store appstate and continue
    loop While running
        opt Each main-thread event
            S->>E: SDL_AppEvent
            E->>A: HandleEvent
        end
        break Close requested
            E-->>S: SDL_APP_SUCCESS
        end
        S->>E: SDL_AppIterate
        E->>A: Tick
        alt A window is visible
            A->>G: PrepareFrame before panel drawing
            A->>A: Finish UI and update scene
            A->>G: RenderFrame
        else All windows hidden
            A->>A: Cancel capture and request event wait
        end
    end
    S->>E: SDL_AppQuit
    E->>A: Shutdown and release application
```

## Who owns the application?

`SDL_AppInit` creates a `Core::Unique<Editor::EditorApplication>`. The base constructor initializes [[Logger]]. `Init` selects Vulkan, starts SDL video, creates the dispatcher and main window, initializes graphics and UI, then calls the editor hook. [[EditorApplication]] creates ImPlot, [[DemoScene]] and the panels. The clock starts after this work.

After initialization, `app.release()` passes the pointer through SDL's `appstate`. Event and iteration callbacks borrow it. They return `SDL_APP_CONTINUE` while `IsRunning()` is true and `SDL_APP_SUCCESS` on normal exit. An event can end the session before another `Tick`. See [[Event System]] and [[Core Runtime]] for the two ways a CPU frame can start.

## Shutdown

`SDL_AppQuit` takes ownership again with `Core::Unique`. If the pointer is valid, it calls `Shutdown` before the owner leaves scope. SDL performs its own quit after the callback returns.

```mermaid
flowchart TD
    Stop[SDL_AppQuit takes ownership] --> Cancel[Cancel any open CPU frame]
    Cancel --> Idle[Wait for the device]
    Idle --> Input[Release camera controller]
    Input --> Scene[Release panels, scene and ImPlot]
    Scene --> GPU[Shut down the Vulkan UI backend]
    GPU --> UI[Destroy SDL ImGui backend and context]
    UI --> Context[Release graphics context and surface]
    Context --> W[Release main window and application]
    W --> SDL[SDL completes shutdown]
```

Keep the dispatcher alive through controller destruction and the logical device alive through scene destruction. See [[Resource Ownership]] for the GPU dependencies and [[Window Performance]] for native window moves.

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
