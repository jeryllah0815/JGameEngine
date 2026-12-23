---
type: system
status: implemented
subsystem: profiling
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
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

In this capture, `DrawFrame` accounts for about 17.95 ms of 19.50 ms, but only 0.007 ms is self time. Expand it before optimizing the function body. A long wait inside [[VulkanFrameResource]] or [[VulkanSwapchain]] can reflect pacing or GPU backpressure. The panel measures elapsed CPU time including waits. GPU execution requires separate timestamp measurements.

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

The hierarchy follows instrumented scopes. Uninstrumented work such as `UpdateVisibility` above contributes to the parent's self time. The internal path records the thread that begins the frame. See [[ProfileRecorder]] for cancellation and [[Application Lifecycle]] for loop order.

## Source

- [core/src/Debug/Profiler.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Debug/Profiler.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/DemoScene.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ProfilerPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ProfilerPanel.cpp)
