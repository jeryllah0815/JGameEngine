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

# Vulkan Frame Flow

Two indices serve different purposes. `m_CurrentFrame` selects a reusable frame slot and its scene texture. `imageIndex` selects an acquired main swapchain image. [[Application]] can build a UI using the slot texture before [[VulkanContext]] knows the image index.

```mermaid
sequenceDiagram
    participant A as Application
    participant C as VulkanContext
    participant F as Frame slot
    participant S as Main swapchain
    participant Q as Graphics queue
    participant I as ImGui backend
    A->>C: BuildUI calls PrepareFrame
    C->>F: WaitUntilAvailable
    C->>C: Apply scene size to this slot
    A->>I: Build UI with the prepared texture
    A->>C: DrawFrame calls RenderFrame
    opt Main drawable and update due
        C->>S: Try to recreate
    end
    break UI backend needs rebuild
        C-->>A: Return before acquire or fence reset
    end
    opt Main drawable
        C->>S: AcquireNextImage
        S-->>C: Image index or out of date
    end
    C->>F: Write UBO and record scene
    opt Image acquired
        C->>F: Record main UI pass
    end
    C->>F: Reset fence
    C->>Q: Submit commands with fence unless deferred
    opt Image acquired
        C->>S: Present waits on image semaphore
    end
    C->>I: Update and render platform windows
    opt Fence deferred for multiple viewports
        C->>Q: Empty submit with slot fence
    end
    C->>C: Advance slot modulo two
```

## What changes when the main window is unavailable?

Check which SDL windows remain visible first. The owner relationship in [[Detached Windows]] can cause the entire group to minimize together. The second row below applies only if a detached window remains visible.

| Condition | Work this tick |
| --- | --- |
| All windows hidden or minimized | [[Core Runtime]] cancels capture and skips the frame |
| Main hidden with a visible detached window | Record the scene, omit main acquire, main UI, both main semaphores and present. Render platform windows |
| Acquire returns out of date | Continue with the same scene-only command buffer and schedule a main rebuild |
| Acquire returns suboptimal | Use the image and present it. Queue a rebuild |
| Main rebuild changes UI compatibility | Skip submission and slot advance. The next `BuildUI` restarts the backend before preparing the same slot |

`ResetFence` runs only when submission is about to happen. [[Synchronization]] explains why a detached panel can extend the slot's lifetime beyond the main submission. See [[Swapchain Recreation]], [[Scene Target Resize]] and [[Window Performance]] for the corresponding profiler scopes.

For attachment layouts see [[Offscreen Rendering]]. For per-draw data see [[Descriptors and Uniforms]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
