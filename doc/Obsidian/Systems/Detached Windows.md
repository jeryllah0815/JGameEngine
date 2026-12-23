---
type: system
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - windowing
  - sdl
  - diagram
---

# Detached Windows

Drag **Profiler** out of the editor, then move it over the dockspace. Three independent decisions determine how the panel follows the pointer, how you see a drop target and which windows come forward when you click.

| Behavior | Implementation in [[ImGuiLayer]] | Result |
| --- | --- | --- |
| 0K.6 movement | `ProcessEvent` checks `SDL_EVENT_WINDOW_MOVED` | A matching position report during a left drag can be ignored |
| 0K.6B preview | `io.ConfigDockingTransparentPayload = true` | ImGui draws docking boxes on the target and requests translucency for the dragged panel |
| 0K.6C ownership | `io.ConfigViewportsNoDefaultParent = false` | Ordinary detached panels use the main viewport as their default owner |

## Why a window could move only every other frame

ImGui asks SDL to place a detached window at a new position. SDL can report the move back on a later callback. Normally the ImGui SDL3 backend marks `PlatformRequestMove` so the native position takes precedence. That is useful when a window manager moves a window. When the coordinates already match, this can suppress the next pointer-driven update.

```mermaid
sequenceDiagram
    participant G as ImGui
    participant S as SDL3
    participant A as Application
    participant L as ImGuiLayer
    G->>S: Set detached window position
    S->>A: SDL_AppEvent with WINDOW_MOVED
    A->>L: ProcessEvent
    alt Left drag, secondary viewport and matching coordinates
        L-->>A: Skip duplicate notification
    else Main, unknown or changed position, or no drag
        L->>G: Forward through the SDL3 backend
    end
    A->>A: Continue engine event handling
```

The SDL3 backend stores the SDL window ID in `PlatformHandle`. The filter looks up the viewport using that ID, then compares the integer X and Y values against `event.window.data1` and `data2`. A matching position is a heuristic. It does not prove who initiated the move. The check uses ImGui’s current drag state at event delivery. Resize, focus, close and mouse motion events pass through as usual. See [[Event System]].

## Why the icons can appear to trail

The main window and a detached window can present at different times. With opaque docking previews ImGui can draw the same target on both surfaces. The translucent preview puts the indicators on the destination alone. While hovering a valid target, the pinned ImGui version requests about 50% opacity for a separate dragged window. The compositor controls the visible result.

This setting changes the preview. For allocation costs or waits during a resize, follow [[Window Performance]] and [[Swapchain Recreation]].

## Focus, stacking and minimization

```mermaid
flowchart TD
    Main[Main SDL window] -->|default owner| Panels[Detached Profiler and Inspector]
    Panels --> Action{Action on Xfwm4}
    Action -->|Click any member| Raise[Raise all three windows]
    Raise --> Focus[Keep the clicked window active]
    Action -->|Minimize editor| Hide[Hide all three until restore]
    Action -->|Click another app| Front[Let that app come forward]
```

The SDL3 backend calls `SDL_SetWindowParent`. On Windows this sets the owner of a top-level window. On X11 it sets `WM_TRANSIENT_FOR`. [[EditorApplication]] still owns the C++ panels. Native ownership governs stacking and visibility. It does not repeatedly call `SDL_RaiseWindow` or enable desktop-wide always-on-top mode.

On the tested Xfwm4 desktop, clicking any of the three windows raised the group. Minimizing the editor hid the entire group. Other window managers can vary. Windows normally hides owned windows when their owner is minimized. If a separate window does stay visible, [[Core Runtime]] still ticks and [[Vulkan Frame Flow]] can skip main presentation. Closing a secondary panel leaves the editor running.

See [[Editor and Docking]], [[Milestone Checks]] and [[Synchronization]].

## Backend references

- [ImGui SDL3 move handling](https://github.com/ocornut/imgui/blob/144727fad6ded3055d388dadc4072c9c25ee1891/backends/imgui_impl_sdl3.cpp#L520-L533) and [position update guard](https://github.com/ocornut/imgui/blob/144727fad6ded3055d388dadc4072c9c25ee1891/imgui.cpp#L17912-L17918)
- [Dock preview draw lists](https://github.com/ocornut/imgui/blob/144727fad6ded3055d388dadc4072c9c25ee1891/imgui.cpp#L20426-L20444) and [default viewport parent](https://github.com/ocornut/imgui/blob/144727fad6ded3055d388dadc4072c9c25ee1891/imgui.cpp#L17846-L17862)
- [SDL3 parent setup](https://github.com/ocornut/imgui/blob/144727fad6ded3055d388dadc4072c9c25ee1891/backends/imgui_impl_sdl3.cpp#L1085-L1113), [Win32 ownership](https://github.com/libsdl-org/SDL/blob/af65db009709c9e146052b8734dd2864949fcd5f/src/video/windows/SDL_windowswindow.c#L2357-L2377) and [X11 transient hint](https://github.com/libsdl-org/SDL/blob/af65db009709c9e146052b8734dd2864949fcd5f/src/video/x11/SDL_x11window.c#L1384-L1399)

## Source

- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
