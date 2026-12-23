---
type: system
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - system
  - windowing
---

# Milestone Checks

Use [[Build and Dependencies]] to launch a Debug build. Start a fresh log interval and watch for validation errors in [[ConsolePanel]] and `logs/JGameEngine.log`. For synchronization diagnostics set `VK_LAYER_ENABLES=VK_VALIDATION_FEATURE_ENABLE_SYNCHRONIZATION_VALIDATION_EXT` before launch.

| Exercise | Expected result | Inspect on failure |
| --- | --- | --- |
| Let the scene run | Two moving horses with different surface detail | [[DemoScene]], [[Asset Pipeline]] |
| Right-click inside and outside the scene, release, press Escape, change focus | Capture starts only on the image and releases cleanly | [[FreeCameraController]], [[Event System]] |
| Dock, undock and resize the viewport in portrait and landscape | The scene fits the panel and adapts to its pixel size | [[ViewportPanel]], [[Swapchain Recreation]] |
| Minimize the editor and restore it | Owned windows may hide with the editor. If one stays visible, it can still render and accept input | [[Detached Windows]], [[Vulkan Frame Flow]] |
| Select three console rows using Shift, copy, filter and clear | Clipboard preserves order. Clearing leaves file history intact | [[Logger]], [[ConsolePanel]] |
| Close a detached panel then use Window to restore it | Editor stays open and the panel returns | [[Editor and Docking]] |
| Close the main window | No Vulkan lifetime diagnostics on exit | [[Resource Ownership]] |

## Window callbacks and resize

Keep a docked profiler open for the first three checks. Use [[Window Performance]] for the expected call tree.

| Exercise | Expected result |
| --- | --- |
| Hold the native title bar, move the main window, then release | Check animation during the drag separately from the first focus change. Movement at constant pixel size should leave the main swapchain alone |
| Drag only the divider beside the scene, then stop | The image stays in proportion. Both slots settle to the accepted size. No main recreation log is expected from the panel alone |
| Resize the main window continuously | Some rebuild logs are normal. The final extent should settle after release. An out-of-date surface can bypass the 50 ms interval |
| Detach the scene, then move and resize it | Look for platform work followed by `Signal frame fence`. Check for stale images and synchronization errors |
| Hide every window, then restore one | History stops advancing while hidden. Resume without applying the whole idle interval to the camera or scene |
| Quit from a main close event | No incomplete frame published during [[Application Lifecycle]] shutdown |

## Detached window checks

1. Drag Profiler and Inspector outside the editor. Move a panel at fixed size, then resize it. A move should follow the pointer without a main swapchain rebuild.
2. Drag a panel over the dockspace. The destination should show one set of docking indicators. The dragged panel should be translucent where window opacity is supported. Release and confirm the panel returns to the editor.
3. Place a different application over part of the three windows. Click an exposed part of the editor. Repeat from the other app for Profiler and Inspector. Check both stacking and keyboard focus. Another application must still be able to come forward.
4. Minimize and restore the main editor. Record which windows disappear and reappear. Check for stuck input and continued rendering on any window that remains visible.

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

## Coverage at d44530d

The pushed SDL3 integration was compiled and linked on Linux with both profilers enabled. In the X11 drag test a detached Viewport requested 50% window opacity over the editor and returned to the main window on release. The test read the opacity property. Visual alpha blending depends on the compositor.

With Xfwm4, the detached Profiler and Inspector both named the editor as their transient owner. Activating any member raised the three windows and kept the clicked one active. Another app came forward normally. Minimizing and restoring the editor hid and restored all three windows. The editor exited cleanly. See [[Detached Windows]] for implementation details.

## Previous coverage at 3881119

Linux checks used X11 under Xvfb with Mesa Lavapipe and Khronos synchronization validation. Both profiler options were enabled. The editor built and linked. The viewport animated during the test, resized, detached and remained interactive with the main window minimized. Mouse capture, right-button release, Escape, focus loss, restoring the main window and closing the detached viewport all passed. The editor shut down cleanly with no reported Vulkan validation errors.

A separate main-window run moved at constant size without a main rebuild log, then resized repeatedly and finished at 1000 × 860. A panel-only drag produced the sample in [[Window Performance]]. Counts and environment details are in the repository’s `doc/VALIDATION.md`.

## Prior profiler coverage

At `65919ca` the Linux editor built with both backends enabled. An Xvfb smoke test opened the profiler, expanded BuildUI, selected a sample and closed the editor with exit code zero. The screenshot in [[CPU Profiling]] records this run. The table above includes manual follow-up checks.

## Earlier editor checks

At `e027579`, Linux Debug checks used Xvfb and Mesa Lavapipe with synchronization validation requested. The scene animated, camera capture and release worked, and the detached viewport continued while the main window was hidden. Console selection, clipboard, filtering, clearing, resize, reopening and saved docking were exercised. The runs reported no Vulkan validation errors.

## Still to check

Repeat on native Windows, particularly title-bar hold, group focus, minimize and restore, docking opacity, multi-monitor DPI and detached color matching. Use an optimized build for performance comparisons. The Linux checks exercise behavior with an external harness. They do not establish native frame pacing.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ConsolePanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ConsolePanel.h)
- [editor/src/Panels/ConsolePanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ConsolePanel.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
- [core/src/Core/UI/ImGuiLayer.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/UI/ImGuiLayer.cpp)
