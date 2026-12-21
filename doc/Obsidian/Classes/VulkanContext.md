---
type: class
status: implemented
subsystem: vulkan
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - vulkan
  - class
---

# VulkanContext

Concrete [[GraphicsContext]] coordinating a window surface, [[VulkanDevice]], [[VulkanSwapchain]], two frame slots and the scene and UI renderers. `Init` creates Vulkan infrastructure. `InitUI` runs after [[ImGuiLayer]] creates the ImGui context.

## Where to look

| Symptom | Entry point |
| --- | --- |
| Scene size lags behind a panel | `PrepareFrame` and `ApplyPendingSceneResize` in [[Swapchain Recreation]] |
| Scene missing or incorrectly lit | `RecordScenePass` in [[Descriptors and Uniforms]] |
| Missing UI on the main window | `RecordUIPass` and [[VulkanSwapchainRenderPass]] |
| Detached window stalls | `RenderPlatformWindows` and [[Synchronization]] |
| Wrong texture or flicker | `GetSceneColorTexture` and `m_CurrentFrame` in [[Vulkan Frame Flow]] |

Scene and material factories produce [[VulkanMesh]], [[VulkanTexture2D]] and [[VulkanMaterial]]. The context owns backend infrastructure while [[DemoScene]] owns these returned objects. See [[Resource Ownership]].

## Source

- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
