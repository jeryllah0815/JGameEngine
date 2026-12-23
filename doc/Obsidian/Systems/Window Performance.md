---
type: guide
status: reference
subsystem: profiling
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - profiling
  - windowing
  - sdl
  - vulkan
  - editor
  - diagram
---

# Window Performance

Start with **Window → Profiler** and the [[ConsolePanel]]. Keep the Profiler docked for a baseline. Let startup samples leave the 300-frame history. Change one thing, select a slow frame, then compare it with a nearby quiet frame. Check **Dropped** before trusting self times. See [[CPU Profiling]] for the controls.

## Find the expensive call

```mermaid
flowchart TD
    Frame[Select a slow frame] --> Top{Largest CPU scope?}
    Top -->|HandleEvent| Events[Check event count and focus changes]
    Top -->|BuildUI| Prep[Expand PrepareFrame]
    Top -->|DrawFrame| Render[Expand RenderFrame]
    Prep --> Fence[WaitUntilAvailable]
    Prep --> Target[ApplyPendingSceneResize]
    Render --> Chain[RecreateSwapchain]
    Render --> Windows[RenderPlatformWindows]
    Render --> Pace[Acquire, submit and present]
```

If `PrepareFrame` is small, inspect panel work under `BuildUI`. If the top-level rows do not explain the frame, the elapsed interval may include uninstrumented work or gaps between SDL callbacks. The graph measures host time. It cannot identify a GPU bottleneck on its own.

## Read a real resize sample

![Frame 439 during a Linux panel drag with the slot wait and target replacement visible under PrepareFrame](../Attachments/Profiler-Scene-Resize.png)

This capture comes from `3881119`. The selected frame took **15.967 ms** on Linux with software Vulkan. Under `Application::BuildUI → VulkanContext::PrepareFrame`, the slot wait took **0.111 ms** and replacing the target took **0.694 ms**. The parent total of **0.822 ms** already includes both. Adding parent and children would double-count the cost. The larger branch here is `DrawFrame` at **14.621 ms**. Expand it before attributing this frame’s cost to resizing.

`ApplyPendingSceneResize` checks for a mismatch every preparation. Its profiling scope starts **after** the early return, so a missing row usually means no replacement was necessary. [[Scene Target Resize]] explains why adjacent frames can both show that row.

## Reproduce one behavior at a time

| Action | What to inspect |
| --- | --- |
| Click between the editor and a detached panel without moving either | Compare `HandleEvent` calls, `WaitUntilAvailable` and platform work. A focus change alone does not identify the cause of a spike |
| Hold and drag the main title bar without resizing | Check that animation advances during the drag. At a fixed drawable size, ordinary motion should produce no main recreation log |
| Drag only a divider beside the docked scene | Expect occasional `ApplyPendingSceneResize` under `PrepareFrame`. The main swapchain should stay intact |
| Resize the main window | Match `RecreateSwapchain → WaitIdle` to `Swapchain recreated at …`. A docked panel may also request a new scene size |
| Move, then separately resize, a detached panel | Compare `ImGui::UpdatePlatformWindows` with `ImGui::RenderPlatformWindowsDefault` under `RenderPlatformWindows`. Look for `Signal frame fence` under `RenderFrame` |
| Minimize and restore the editor group | Inspect which windows actually hide. If all are hidden, recording stops. A visible detached panel can keep the editor ticking |

## Distinguish slow movement from a slow frame

If the CPU frame time looks steady while a detached window moves in steps, compare the interval between `ImGui::UpdatePlatformWindows` calls with the interval between actual `Platform_SetWindowPos` calls. Counting the latter needs temporary instrumentation. In a previous Linux drag test the backend received only 86 position updates in 169 platform updates. With the move filter at `406daa9` it received 127 in 128. These counts describe movement cadence in two Linux test runs.

If the window follows the pointer but the dock indicators trail, check `ConfigDockingTransparentPayload` in [[ImGuiLayer]]. If focus or stacking is wrong, check ownership in [[Detached Windows]]. Each behavior has a separate control.

## Two details that affect interpretation

**Windows title-bar drags.** The pinned [SDL Win32 event handler](https://github.com/libsdl-org/SDL/blob/af65db009709c9e146052b8734dd2864949fcd5f/src/video/windows/SDL_windowsevents.c#L1945-L1956) installs a timer during a native move or resize. [SDL’s live resize handler](https://github.com/libsdl-org/SDL/blob/af65db009709c9e146052b8734dd2864949fcd5f/src/video/SDL_video.c#L4490-L4500) can run the main callbacks during that modal operation. This lets ticks continue. Timer scheduling, presentation and device waits can still produce uneven frames. Check native Windows separately from X11.

**Detached windows.** The engine places a fence after the platform submissions. `Signal frame fence` measures the cost of submitting it. `WaitUntilAvailable` measures the later host wait. The pinned [ImGui swapchain helper](https://github.com/ocornut/imgui/blob/144727fad6ded3055d388dadc4072c9c25ee1891/backends/imgui_impl_vulkan.cpp#L1788-L1796) also calls `vkDeviceWaitIdle` when rebuilding its own window resources. That time can appear inside an ImGui scope without a separate `VulkanContext::WaitIdle` row.

See [[Application Lifecycle]], [[Core Runtime]], [[Synchronization]], [[Swapchain Recreation]] and [[Milestone Checks]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
- [editor/src/Panels/ProfilerPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ProfilerPanel.cpp)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
