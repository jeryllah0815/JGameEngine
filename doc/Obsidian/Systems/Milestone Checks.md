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

# Milestone Checks

Use [[Build and Dependencies]] to launch a Debug build. Start a fresh log interval and watch for validation errors in [[ConsolePanel]] and `logs/JGameEngine.log`. For synchronization diagnostics set `VK_LAYER_ENABLES=VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT` before launch.

| Exercise | Expected result | Inspect on failure |
| --- | --- | --- |
| Let the scene run | Two moving horses with different surface detail | [[DemoScene]], [[Asset Pipeline]] |
| Right-click inside and outside the scene, release, press Escape, change focus | Capture starts only on the image and releases cleanly | [[FreeCameraController]], [[Event System]] |
| Dock, undock and resize the viewport in portrait and landscape | The scene fits the panel and adapts to its pixel size | [[ViewportPanel]], [[Swapchain Recreation]] |
| Minimize the main window while the detached scene remains visible | Animation and input continue without repeated main acquire errors | [[Vulkan Frame Flow]] |
| Select three console rows using Shift, copy, filter and clear | Clipboard preserves order. Clearing leaves file history intact | [[Logger]], [[ConsolePanel]] |
| Close a detached panel then use Window to restore it | Editor stays open and the panel returns | [[Editor and Docking]] |
| Close the main window | No Vulkan lifetime diagnostics on exit | [[Resource Ownership]] |

## CPU profiler checks

Enable the internal option in [[Build and Dependencies]]. Open **Window → Profiler** and follow [[CPU Profiling]].

| Exercise | Expected result |
| --- | --- |
| Let live history fill | The newest point stays at slot 299. Stored frames stay at or below 300 |
| Select a sample and scrub | Capture pauses while the scene keeps updating. Frame number and [[ProfileHierarchy]] follow the selection |
| Zoom while paused, Shift-drag, then reset | Pan keeps the selected frame. Reset restores the history range |
| Expand BuildUI on a populated frame | [[ProfilerPanel]] shows its own graph and hierarchy scopes beneath OnDraw |
| Pause, clear, then resume | No stale rows while empty. New completed frames repopulate [[ProfileHistory]] |
| Enable both options and connect Tracy | Internal pause leaves external zones available |

## Coverage

At `65919ca` the Linux editor built with both backends enabled. An Xvfb smoke test opened the profiler, expanded BuildUI, selected a sample and closed the editor with exit code zero. The screenshot in [[CPU Profiling]] records this run. The table above includes manual follow-up checks.

## Earlier editor checks

At `e027579`, Linux Debug checks used Xvfb and Mesa Lavapipe with synchronization validation requested. The scene animated, camera capture and release worked, and the detached viewport continued while the main window was hidden. Console selection, clipboard, filtering, clearing, resize, reopening and saved docking were exercised. The runs reported no Vulkan validation errors.

Native Windows hardware, multi-monitor DPI changes, detached color matching and Release builds need separate coverage. This checklist describes manual tests. The test harness is external to the repository.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ConsolePanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ConsolePanel.h)
- [editor/src/Panels/ConsolePanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ConsolePanel.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.cpp)
