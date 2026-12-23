---
type: architecture
status: implemented
subsystem: architecture
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - architecture
  - diagram
---

# Architecture Overview

[[EditorApplication]] supplies the demo, panels and menu. SDL3 schedules events and ticks. [[Application]] owns the camera, platform integration and selected [[GraphicsContext]]. The editor describes the scene through [[DrawCommand]] and [[RenderFrameData]]. The backend owns rendering and presentation.

```mermaid
flowchart TB
    SDL[SDL3 callbacks] -->|appstate| Editor[EditorApplication]
    Editor --> Scene[DemoScene]
    Editor --> Panels[Dockable panels]
    Editor -->|inherits| App[Application]
    App -->|frame boundaries| Rec[ProfileRecorder]
    Rec -->|completed frames| H[ProfileHistory]
    H -->|CPU timings| Panels
    App -->|input| Platform[ImGuiLayer and EventDispatcher]
    App -->|frame data| Context[GraphicsContext]
    Scene -->|mesh and material references| Draws[Draw commands]
    Draws --> Context
    Context --> VK[VulkanContext]
    VK --> Target[Offscreen scene texture]
    Target -->|sampled in Viewport| Panels
    Panels -->|ImGui draw data| UI[VulkanImGuiRenderer]
    UI --> Main[Main swapchain]
    UI --> Extra[Detached windows]
```

[[CPU Profiling]] follows the recording path from [[Application]] to [[ProfilerPanel]]. Optional Tracy zones share the same call sites.

## Three useful boundaries

- [[Application Lifecycle]] shows how SDL calls into [[Core Runtime]]. [[Editor and Docking]] decides which widgets and images it contains.
- [[Asset Pipeline]] prepares CPU data. [[VulkanMesh]] and [[VulkanTexture2D]] handle device allocations and uploads.
- [[Offscreen Rendering]] produces a sampled image. [[VulkanSwapchainRenderPass]] draws the main UI into an acquired image. Secondary windows go through the ImGui backend.

See [[API Boundaries]], [[Resource Ownership]] and [[Home]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/GraphicsContext.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
