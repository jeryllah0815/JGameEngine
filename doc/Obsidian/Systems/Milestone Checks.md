---
type: system
status: implemented
subsystem: editor
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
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

## Coverage at this snapshot

Linux Debug checks used Xvfb and Mesa Lavapipe with synchronization validation requested. The scene animated, camera capture and release worked, and the detached viewport continued while the main window was hidden. Console selection, clipboard, filtering, clearing, resize, reopening and saved docking were exercised. The runs reported no Vulkan validation errors.

Native Windows hardware, multi-monitor DPI changes, detached color matching and Release builds need separate coverage. This checklist describes manual tests. The test harness is external to the repository.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Editor.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ConsolePanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ConsolePanel.h)
- [editor/src/Panels/ConsolePanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ConsolePanel.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ViewportPanel.cpp)
