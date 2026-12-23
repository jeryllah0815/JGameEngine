---
type: system
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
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
    A->>G: PrepareFrame waits for slot and checks size
    A->>G: Renderer NewFrame
    A->>I: SDL NewFrame then ImGui NewFrame
    A->>E: OnImGuiRender
    E->>V: Draw with current capture state
    V->>G: Request pixel size for a later preparation
    V->>G: Get scene texture and register it
    V->>V: Image and hover test
    V-->>E: Window handle and input intent
    E->>A: Configure camera input
    A->>I: EndFrame produces draw data
    A->>G: RenderFrame after update
```

## Moving and docking

[[Detached Windows]] follows a move from ImGui to SDL and back. A left drag can produce a redundant position notification. The event filter skips that notification. When the panel reaches a dock target, the destination draws the indicators and the dragged panel can turn translucent.

The editor is the default native owner for ordinary detached panels. Click the editor, Profiler and Inspector in turn to check group stacking. Minimize and restore the editor to check whether your desktop also hides the owned panels.

## When a detached viewport keeps updating

[[ImGuiLayer]] checks every platform window for visibility. When only the detached scene is visible, [[Core Runtime]] keeps ticking and [[Vulkan Frame Flow]] skips main presentation. The scene texture stays valid through the detached draw because the slot fence covers its graphics submission. See [[Synchronization]].

The panel fits the actual texture into its current content region while the new pixel size is pending. [[Scene Target Resize]] covers the timing. [[Window Performance]] separates the cost of moving a native window from changing its dimensions.

## Adding a panel

1. Derive from [[EditorPanel]]. Supply a stable name and initial size. Put widgets inside `OnDraw`.
2. Register the owned panel in `EditorApplication::OnInit` so the menu and draw loop see it. Use `OnHidden` to clear transient input state.
3. Keep native event handling in [[ImGuiLayer]]. Use [[UIRenderer]] for texture registration. Only the backend should handle a Vulkan descriptor.

[[ProfilerPanel]] reads completed CPU frames and plots them with ImPlot. See [[CPU Profiling]] for the controls. [[ConsolePanel]] consumes the logger snapshot. Hierarchy and Inspector are placeholders for future scene data. The [[Hybrid ECS]] proposal describes how selection could connect them. See [[Class Relationships]] and [[Event System]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [editor/src/Panels/EditorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/EditorPanel.h)
- [editor/src/Panels/EditorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/EditorPanel.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
- [editor/src/Panels/ConsolePanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ConsolePanel.h)
- [editor/src/Panels/ConsolePanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ConsolePanel.cpp)
- [editor/src/Panels/HierarchyPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/HierarchyPanel.h)
- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/InspectorPanel.h)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/InspectorPanel.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
