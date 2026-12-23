---
type: class
status: implemented
subsystem: vulkan
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanContext

Concrete [[GraphicsContext]] coordinating a window surface, [[VulkanDevice]], [[VulkanSwapchain]], two frame slots and the scene and UI renderers. `Init` creates Vulkan infrastructure. `InitUI` runs after [[ImGuiLayer]] creates the ImGui context. It verifies presentation support on the graphics queue and passes that queue to [[VulkanImGuiRenderer]].

## Where to look

| Symptom | Entry point |
| --- | --- |
| Scene size lags behind a panel | `PrepareFrame` and `ApplyPendingSceneResize` in [[Scene Target Resize]] |
| Repeated main-window rebuild messages | `SwapchainUpdate` and `RecreateSwapchain` in [[Swapchain Recreation]] |
| Scene missing or incorrectly lit | `RecordScenePass` in [[Descriptors and Uniforms]] |
| Missing UI on the main window | `RecordUIPass` and [[VulkanSwapchainRenderPass]] |
| Detached window stalls | `RenderPlatformWindows`, `Signal frame fence` and [[Synchronization]] |
| Wrong texture or flicker | `GetSceneColorTexture` and `m_CurrentFrame` in [[Vulkan Frame Flow]] |

Scene and material factories produce [[VulkanMesh]], [[VulkanTexture2D]] and [[VulkanMaterial]]. The context owns backend infrastructure while [[DemoScene]] owns these returned objects. See [[Resource Ownership]].

[[Window Performance]] maps [[CPU Profiling]] scopes to work in `BuildUI` and `DrawFrame`. The `vkQueueSubmit` scope measures the command submission. The submission scope ends when the host call returns. GPU work may still be running.

## Source

- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
