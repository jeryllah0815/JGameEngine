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

# Offscreen Rendering

[[VulkanPipeline]] records a depth-tested scene into the current [[VulkanRenderTarget]]. [[ViewportPanel]] submits an image widget referencing the target before draw commands run. The GPU writes the scene before the UI samples it.

```mermaid
flowchart TD
    Mesh[Indexed scene draws] --> Pass[Scene pass with depth]
    Pass -->|1 sample| Color[Sampled color texture]
    Pass -->|2 or 4 samples| MS[MSAA color]
    MS -->|resolve| Color
    Color -->|shader read| Image[Viewport image]
    Image --> Main[Main UI pass]
    Image --> Detached[ImGui platform pass]
    Main --> Present[Main present]
    Detached --> Other[Secondary present]
```

| Target | Framebuffer attachments in order | Result |
| --- | --- | --- |
| Single sample | Color texture, depth | Color ends shader readable |
| Multisampled | MSAA color, depth, resolve texture | Resolve ends shader readable |
| Main window | One swapchain view | Color ends in `PRESENT_SRC_KHR` |

The main [[VulkanSwapchainRenderPass]] only draws ImGui. A detached window uses the ImGui Vulkan backend’s own presentation resources. The scene is rendered once per submitted frame. The CPU can still record the offscreen pass while the panel is hidden.

For a stretched image compare the panel’s pixel request to the actual scene texture. [[Application]] uses the latter for camera aspect. See [[Swapchain Recreation]] and [[Vulkan Frame Flow]].

## Source

- [core/src/Graphics/Vulkan/VulkanPipeline.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanPipeline.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h)
- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ViewportPanel.cpp)
