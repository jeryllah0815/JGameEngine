---
type: system
status: implemented
subsystem: editor
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - editor
  - system
---

# Editor and Docking

[[EditorApplication]] creates a dockspace over the main viewport. The Window menu toggles each [[EditorPanel]]. Drag a tab to a docking target or beyond the main window to create a native platform window. Closing a detached panel should leave the editor running.

```mermaid
sequenceDiagram
    participant A as Application
    participant I as ImGuiLayer
    participant E as EditorApplication
    participant V as ViewportPanel
    participant G as GraphicsContext
    A->>G: PrepareFrame and renderer NewFrame
    A->>I: SDL NewFrame then ImGui NewFrame
    A->>E: OnImGuiRender
    E->>V: Draw with current capture state
    V->>G: RequestSceneResize in pixels
    V->>G: Get scene texture and register it
    V->>V: Image and hover test
    V-->>E: Window handle and input intent
    E->>A: Configure camera input
    A->>I: EndFrame produces draw data
    A->>G: RenderFrame after update
```

## Adding a panel

1. Derive from [[EditorPanel]]. Supply a stable name and initial size. Put widgets inside `OnDraw`.
2. Register the owned panel in `EditorApplication::OnInit` so the menu and draw loop see it. Use `OnHidden` to clear transient input state.
3. Keep native event handling in [[ImGuiLayer]]. Use [[UIRenderer]] for texture registration. Only the backend should handle a Vulkan descriptor.

[[ProfilerPanel]] reads completed CPU frames and plots them with ImPlot. See [[CPU Profiling]] for the controls. [[ConsolePanel]] consumes the logger snapshot. Hierarchy and Inspector are placeholders for future scene data. See [[Class Relationships]] and [[Event System]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
- [editor/src/Panels/EditorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/EditorPanel.h)
- [editor/src/Panels/EditorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/EditorPanel.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.cpp)
- [editor/src/Panels/ConsolePanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ConsolePanel.h)
- [editor/src/Panels/ConsolePanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ConsolePanel.cpp)
- [editor/src/Panels/HierarchyPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/HierarchyPanel.h)
- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/InspectorPanel.h)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/InspectorPanel.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/UI/ImGuiLayer.cpp)
