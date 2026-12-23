---
type: architecture
status: implemented
subsystem: architecture
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - architecture
  - diagram
---

# Application Lifecycle

The executable enters through `editor/src/Editor.cpp`. Its stack-allocated [[EditorApplication]] delegates `Init` and `Run` to [[Application]]. Logger initialization occurs in the base constructor.

```mermaid
sequenceDiagram
    participant E as EditorApplication
    participant A as Application
    participant G as GraphicsContext
    participant I as ImGuiLayer
    E->>A: Init
    A->>A: Select Vulkan, start SDL, create dispatcher and window
    A->>G: Create and Init
    A->>I: Create context and SDL backend
    A->>G: InitUI
    A->>A: Create camera controller
    A->>E: OnInit creates ImPlot, scene and panels
    loop While running
        A->>A: Reset input, wait if hidden, begin CPU capture
        A->>A: Pump events and clamp delta
        break Quit requested
            A->>A: Cancel capture and exit loop
        end
        alt Any visible window
            A->>G: PrepareFrame and UI renderer NewFrame
            A->>I: NewFrame
            A->>E: OnImGuiRender
            A->>I: EndFrame
            A->>E: Update camera then OnUpdate
            A->>G: RenderFrame
            A->>A: End CPU frame
        else All hidden
            A->>A: Cancel CPU frame and skip drawing
        end
    end
```

[[ProfileRecorder]] publishes balanced frames after drawing. [[ProfilerPanel]] inspects earlier frames during the UI pass. See [[CPU Profiling]].

Building the UI first lets [[ViewportPanel]] choose the input window before [[FreeCameraController]] runs. A requested scene size takes effect at the next `PrepareFrame`. See [[Vulkan Frame Flow]] for the acquisition and submission paths.

## Shutdown

```mermaid
flowchart TD
    Stop[Close main window or quit] --> Idle[Wait for device idle]
    Idle --> Input[Destroy controller and unsubscribe]
    Input --> Scene[Release panels, scene and ImPlot]
    Scene --> GPU[ShutdownUI releases Vulkan backend]
    GPU --> UI[Destroy SDL ImGui backend and context]
    UI --> Context[Release GraphicsContext and surface]
    Context --> W[Destroy Window then SDL_Quit]
```

The dispatcher must outlive its subscribers. GPU resources in [[DemoScene]] must be released while the logical device exists. See [[Resource Ownership]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
