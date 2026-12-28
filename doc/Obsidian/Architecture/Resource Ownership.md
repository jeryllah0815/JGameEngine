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

# Resource Ownership

Follow the solid arrows from the owner to the resources it releases. Dotted arrows mark borrowed references and synchronization dependencies. [[Application Lifecycle]] shows the explicit teardown order.

```mermaid
flowchart TB
    State[SDL appstate] -.->|pointer until SDL_AppQuit| E[EditorApplication]
    E --> Scene[DemoScene]
    E --> Panels[Panel collection]
    E -.->|cached pointer| VP[ViewportPanel]
    Panels --> VP
    E --> Plot[ImPlot context]
    Panels --> Prof[ProfilerPanel]
    Prof --> Tree[ProfileHierarchy]
    Scene --> M[Mesh]
    Scene --> T[Color and normal textures]
    Scene --> Mat[Two materials]
    Scene --> D[DrawCommand array]
    D -.-> M
    D -.-> Mat
    Mat -.->|descriptor references| T
    VP -.-> G[GraphicsContext]
```

[[EditorApplication]] releases [[ProfilerPanel]] and its [[ProfileHierarchy]] before destroying ImPlot. The engine keeps [[ProfileHistory]] independently of panel lifetime.

[[DrawCommand]] stores borrowed pointers. Keep [[Mesh]], [[Material]] and their [[Texture2D]] instances alive through GPU completion. The two materials share images, so deleting one material must leave the textures available to the other.

```mermaid
flowchart LR
    C[VulkanContext] --> D[VulkanDevice]
    C --> S[VulkanSwapchain]
    S --> V[Image views and present semaphores]
    C --> FB[Main framebuffers]
    FB -.-> V
    C --> F[Frame slots]
    F --> B[Command pool and buffer]
    F --> U[UBO and descriptor pool]
    F --> Y[Fence and acquire semaphore]
    C --> R[Offscreen targets]
    R --> RF[Scene framebuffer]
    R --> A[Depth, color and optional MSAA]
    RF -.-> A
    F -.->|slot fence| R
    C --> UI[VulkanImGuiRenderer]
    UI -.->|descriptor| A
```

## Destruction checklist

- Before reusing a slot, wait for its [[VulkanFrameResource]] fence. With multiple ImGui viewports, [[Synchronization]] places that fence after the secondary submissions on the same graphics queue.
- During [[Scene Target Resize]] unregister the current color texture before replacing that slot’s [[VulkanRenderTarget]]. Reverse member destruction releases the framebuffer before its images. The other slot keeps its own target until it is safe to change.
- During [[Swapchain Recreation]] clear main framebuffers before destroying the image views. Vulkan owns the swapchain images.
- During shutdown release editor resources and ImGui GPU state before destroying the context. Release frame slots and targets before the scene pipeline, then main framebuffers, presentation pass and swapchain. Destroy the logical device before the surface, debug messenger and instance.

See [[VulkanDevice]], [[VulkanFramebuffer]], [[VulkanImage]] and [[VulkanImGuiRenderer]].

## Source

- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
- [core/src/Graphics/Vulkan/VulkanFrameResource.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [core/src/Graphics/Vulkan/VulkanFrameResource.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanFrameResource.cpp)

## ECS ownership

See [[ECS Ownership and Lifetimes]] for registry, command-buffer and edit-context ownership, borrowed component access and the required member destruction order.
