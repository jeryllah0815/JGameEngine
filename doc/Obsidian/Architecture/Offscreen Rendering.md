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

# Offscreen Rendering

[[VulkanContext]] uses [[VulkanPipeline]] to record a depth-tested scene into the current [[VulkanRenderTarget]]. [[ViewportPanel]] submits an image widget referencing the target before draw commands run. The GPU writes the scene before the UI samples it.

```mermaid
flowchart TD
    Slot[Prepared slot target] --> Pass[Scene pass with depth]
    Mesh[Indexed scene draws] --> Pass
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

A pending request can leave unused space in the panel while the current texture retains its aspect ratio. [[Application]] uses that texture for the camera aspect. Compare the two slots in [[Scene Target Resize]] before investigating [[Swapchain Recreation]]. See [[Vulkan Frame Flow]] for the order of work.

## Source

- [core/src/Graphics/Vulkan/VulkanPipeline.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanPipeline.h)
- [core/src/Graphics/Vulkan/VulkanPipeline.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanPipeline.cpp)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.h)
- [core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchainRenderPass.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
