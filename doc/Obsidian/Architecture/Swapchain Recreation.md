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

# Swapchain Recreation

Two resize paths can run in the same frame. SDL pixel size drives the main presentation surface. ImGui content size times framebuffer scale drives the scene texture.

```mermaid
flowchart TD
    Main[Main pixel event or WSI status] --> Dirty[Mark swapchain dirty]
    Dirty --> Size{Main surface drawable?}
    Size -->|No| Delay[Defer main rendering]
    Size -->|Yes| Wait[Wait idle and reset command buffers]
    Wait --> Replace[Clear framebuffers and replace swapchain]
    Replace --> Pass[Rebuild presentation pass if format changed]
    Pass --> FB[Create main framebuffers]
    FB --> Check{Format or image counts changed?}
    Check -->|Yes| UI[Restart UI backend next BuildUI]
    Check -->|No| Draw[Continue main rendering]
    Panel[Viewport content size] --> Clamp[Clamp and queue scene size]
    Clamp --> Prep[Next PrepareFrame]
    Prep --> Reuse{Same or zero extent?}
    Reuse -->|Yes| Keep[Keep targets]
    Reuse -->|No| Targets[Wait idle, reset commands, unregister and replace targets]
```

[[VulkanSwapchain]] caches the surface minimum. [[VulkanContext]] compares format, actual image count and the effective minimum `max(2, surface minimum)`. If the UI backend needs replacement, the frame returns before acquire. [[Application]] shuts down the renderer, restarts the SDL backend and initializes the renderer again.

[[ViewportPanel]] fits the current texture while a new size is pending. `ClampSceneExtent` scales both axes by a common factor constrained by [[VulkanDevice]], then clamps each to at least one pixel. A panel resize alone leaves the presentation pass intact. See [[Offscreen Rendering]], [[Swapchain]] and [[Vulkan Frame Flow]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
- [core/src/Graphics/Vulkan/VulkanDevice.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanDevice.h)
- [core/src/Graphics/Vulkan/VulkanDevice.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanDevice.cpp)
