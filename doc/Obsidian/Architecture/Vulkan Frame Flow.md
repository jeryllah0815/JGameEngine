---
type: architecture
status: implemented
subsystem: architecture
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - architecture
  - diagram
---

# Vulkan Frame Flow

A frame slot identifies writable CPU/GPU resources. An acquired image index identifies a presentation destination. These indices can differ. [[Application]] obtains the texture for the current slot while building the UI, before [[VulkanContext]] records this frame.

```mermaid
sequenceDiagram
    participant A as Application
    participant C as VulkanContext
    participant F as Frame slot
    participant S as Main swapchain
    participant Q as Graphics queue
    participant I as ImGui backend
    A->>C: PrepareFrame applies pending scene size
    A->>I: Build UI with current slot texture
    A->>C: RenderFrame with draws and camera
    opt Main visible and dirty
        C->>S: Recreate if extent permits
    end
    alt UI backend needs rebuild
        C-->>A: Return before resetting fence
    else Ready
        C->>F: WaitUntilAvailable
        opt Main drawable
            C->>S: AcquireNextImage
            S-->>C: Image index or out of date
        end
        C->>F: Write UBO and record scene
        opt Image acquired
            C->>F: Record main UI pass
        end
        C->>F: ResetFence
        C->>Q: Submit command buffer with slot fence
        opt Image acquired
            C->>S: Present waits on image semaphore
        end
        C->>I: Update and render platform windows
        C->>C: Advance frame slot modulo two
    end
```

## What to inspect when the image freezes

1. If every SDL window is hidden or minimized, [[Application Lifecycle]] skips the drawing path.
2. A minimized main window can still have a visible detached [[ViewportPanel]]. The scene submission then omits both main swapchain semaphores. See [[Synchronization]].
3. An out-of-date acquire skips the main pass. A suboptimal acquire still supplies a usable image. See [[Swapchain Recreation]].
4. A change to UI compatibility can defer rendering until the next `BuildUI` restarts the backend.

See [[Offscreen Rendering]] for the attachment layouts and [[Descriptors and Uniforms]] for data bound during each draw.

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)
- [core/src/Graphics/Vulkan/VulkanSwapchain.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.h)
- [core/src/Graphics/Vulkan/VulkanSwapchain.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Graphics/Vulkan/VulkanSwapchain.cpp)
