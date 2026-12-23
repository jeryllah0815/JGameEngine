---
type: system
status: implemented
subsystem: runtime
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - runtime
  - system
  - sdl
---

# Core Runtime

SDL calls `HandleEvent` and `Tick` separately. [[Application]] uses `BeginFrameIfNeeded` to reset [[Input]] and open [[CPU Profiling]] once for both paths. This keeps all relative mouse motion delivered before one update.

```mermaid
flowchart TD
    SDL[SDL callbacks] --> Event[Main-thread SDL_AppEvent]
    SDL --> Iterate[SDL_AppIterate]
    Event --> Guard[BeginFrameIfNeeded]
    Guard --> Handle[Handle one event]
    Handle -->|Close| Quit[Cancel in Shutdown]
    Handle -->|Continue| Return[Return to SDL]
    Iterate --> Visible{Any visible window?}
    Visible -->|No| Cancel[Cancel and clear frame flag]
    Cancel --> Idle[Request waitevent or delay 16 ms]
    Visible -->|Yes| Begin[BeginFrameIfNeeded]
    Begin --> Resume[Reset clock if leaving event wait]
    Resume --> Time[Clamp delta to 0 through 0.1 s]
    Time --> UI[BuildUI, Update, DrawFrame]
    UI --> EndCPU[End capture and clear frame flag]
```

## One frame across callbacks

| Incoming calls | Effect |
| --- | --- |
| Two mouse motions, then a visible tick | The first event clears the previous delta. Both events accumulate movement. The tick uses their sum |
| A visible tick with no events | The tick starts the frame itself, so the previous delta cannot carry over |
| Event followed by a hidden tick | The tick cancels the open capture and skips UI, simulation and drawing |
| Main close before another tick | `Shutdown` cancels the remaining capture |

## Visibility and time

[[ImGuiLayer]] checks every ImGui platform window. A live SDL window must have positive pixel dimensions and be neither hidden nor minimized. One visible detached panel keeps the editor active. With the current ownership settings, minimizing the editor can hide the entire group. [[Detached Windows]] explains this platform behavior. [[VulkanContext]] separately checks whether it can present to the main window.

When none qualify, `Tick` requests `SDL_HINT_MAIN_CALLBACK_RATE = "waitevent"` once. If SDL rejects the hint, the fallback is `SDL_Delay(16)`. The first visible tick after a successful wait resets the hint and the previous timestamp, giving the simulation a zero delta. Subsequent updates use `steady_clock` elapsed time clamped to 100 ms. [[ProfileRecorder]] measures its own interval without this clamp.

## Order inside a visible tick

1. `BuildUI` handles any backend restart, then calls `PrepareFrame` before the UI backends start a new frame. [[ViewportPanel]] chooses the current image and camera input window. `EndFrame` finalizes ImGui draw data.
2. `Update` runs [[FreeCameraController]] before the editor updates scene transforms.
3. `DrawFrame` computes [[PerspectiveCamera]] aspect from the actual texture, then submits the borrowed draws and frame data. See [[Vulkan Frame Flow]].

See [[Application Lifecycle]], [[Event System]], [[Window Performance]] and [[Milestone Checks]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Core/UI/ImGuiLayer.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.h)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
