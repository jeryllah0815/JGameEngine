---
type: architecture
status: implemented
subsystem: architecture
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - architecture
  - diagram
---

# Architecture Overview

[[EditorApplication]] supplies the demo, panels and menu. [[Application]] owns the loop, camera, SDL integration and selected [[GraphicsContext]]. The editor describes the scene through [[DrawCommand]] and [[RenderFrameData]]. The backend owns rendering and presentation.

```mermaid
flowchart TB
    Editor[EditorApplication] --> Scene[DemoScene]
    Editor --> Panels[Dockable panels]
    Editor -->|inherits| App[Application]
    App -->|frame boundaries| Rec[ProfileRecorder]
    Rec -->|completed frames| H[ProfileHistory]
    H -->|CPU timings| Panels
    App -->|events| Platform[SDL3 and ImGuiLayer]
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

- [[Core Runtime]] controls when a frame runs. [[Editor and Docking]] decides which widgets and images it contains.
- [[Asset Pipeline]] prepares CPU data. [[VulkanMesh]] and [[VulkanTexture2D]] handle device allocations and uploads.
- [[Offscreen Rendering]] produces a sampled image. [[VulkanSwapchainRenderPass]] presents the main UI. Secondary windows go through the ImGui backend.

See [[API Boundaries]], [[Resource Ownership]] and [[Home]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
- [core/src/Graphics/GraphicsContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/GraphicsContext.h)
- [core/src/Graphics/GraphicsContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/GraphicsContext.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
