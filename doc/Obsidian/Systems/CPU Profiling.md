---
type: system
status: implemented
subsystem: profiling
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - profiling
  - system
  - diagram
  - editor
---

# CPU Profiling

To investigate a slow frame, enable the internal profiler in [[Build and Dependencies]], rebuild and open **Window → Profiler**. The editor can record CPU scopes without a separate viewer. Optional Tracy instrumentation can run alongside it.

## Find the cost of a spike

1. Let the graph fill, then click a spike. The editor keeps running while [[ProfilerPanel]] freezes internal recording. Drag across nearby samples to compare frames.
2. Check **Dropped** first. Missing children make a parent's **Self** time look too high. Expand the largest **Total** row under **CPU Hierarchy** and follow its expensive children. Hover a shortened name for its full signature.
3. Compare **Self** with **Calls**. Ten small calls may cost more than one large call. [[ProfileHierarchy]] explains the aggregation with an example.
4. Expand `Application::BuildUI → ProfilerPanel::OnDraw` to see what the graph and table cost. Close the panel for several frames, reopen it and inspect a frame recorded while hidden.
5. Use **Resume** to collect new frames. Repeat with the same scene, viewport size and build configuration.

![A paused Linux capture with BuildUI expanded and frame 67 selected](../Attachments/Profiler-Linux.png)

In this earlier 0J capture, `DrawFrame` accounts for about 17.95 ms of 19.50 ms, but only 0.007 ms is self time. Expand it before optimizing the function body. A long wait inside [[VulkanFrameResource]] or [[VulkanSwapchain]] can reflect pacing or GPU backpressure. The panel measures elapsed CPU time including waits. GPU execution requires separate timestamp measurements.

## Reading a callback-driven frame

[[Application]] begins the internal frame on the first main-thread event or, if no event arrived, in the visible tick. The interval may span several callbacks. It excludes time before the first call to `BeginFrameIfNeeded` and can include gaps between events and the tick. Hidden ticks and shutdown cancel unfinished captures. The simulation delta has its own clock and clamp.

- Expand `BuildUI → PrepareFrame` to find the slot fence wait and any scene target replacement.
- Expand `DrawFrame → RenderFrame` for acquisition, submission, presentation and platform work. With multiple viewports, `Signal frame fence` follows `RenderPlatformWindows`.
- See [[Window Performance]] for a current screenshot and a checklist for focus, dragging and resizing.

## Where a sample goes

```mermaid
flowchart TB
    Code[Instrumented code] --> Macros[Engine profiling macros]
    Macros -->|Internal enabled| Scope[ProfileScope]
    Scope -->|Begin and end| Rec[ProfileRecorder]
    Rec -->|Completed frame| Hist[ProfileHistory]
    Hist -->|Durations| Graph[ImPlot graph]
    Hist -->|Selected events| Tree[ProfileHierarchy]
    Graph --> Panel[ProfilerPanel]
    Tree --> Panel
    Macros -->|Tracy enabled| Client[Tracy client]
    Client -->|Local connection| Viewer[Tracy viewer]
```

The two paths share instrumentation sites. The editor reads [[ProfileHistory]] directly. Pausing or clearing the panel only affects the internal path. With Tracy enabled, connect the matching viewer locally. Discovery broadcasts are disabled.

## Add a measurement

Include `Debug/Profiler.h` in the implementation file. Use one function zone and a nested block for a named operation.

```cpp
void UpdateScene()
{
    ENGINE_PROFILE_FUNCTION();

    {
        ENGINE_PROFILE_SCOPE("Update transforms");
        UpdateTransforms();
    }

    UpdateVisibility();
}
```

Use stable string literals and braces around named zones. The internal macro caches a scope ID at the call site. A changing entity name would keep the first registered label. Start at system boundaries before adding per-object scopes. Every recorded call consumes an event even when the table groups it with others.

The hierarchy follows instrumented scopes. Uninstrumented work such as `UpdateVisibility` above contributes to the parent's self time. The internal path records the thread that begins the frame. See [[ProfileRecorder]] for cancellation and [[Application Lifecycle]] for callback order.

## Source

- [core/src/Debug/Profiler.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/Profiler.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ProfilerPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ProfilerPanel.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
