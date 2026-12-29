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

# Class Relationships

Read `<|--` as inheritance, `*--` as ownership and `..>` as use. A pointer to a panel, texture or mesh may be borrowed. Follow [[Resource Ownership]] before changing destruction order.

```mermaid
classDiagram
    class Application {
        +Init()
        +HandleEvent(event)
        +Tick()
        +IsRunning() bool
        +Shutdown()
        -BeginFrameIfNeeded()
    }
    Application <|-- EditorApplication
    Application *-- Window
    Application *-- ImGuiLayer
    Application *-- EventDispatcher
    Application *-- FreeCameraController
    FreeCameraController ..> EventDispatcher
    Application *-- PerspectiveCamera
    FreeCameraController ..> PerspectiveCamera
    EditorApplication *-- DemoScene
    EditorApplication *-- EditorPanel
    EditorPanel <|-- ViewportPanel
    EditorPanel <|-- ConsolePanel
    EditorPanel <|-- ProfilerPanel
    ProfilerPanel *-- ProfileHierarchy
    EditorPanel <|-- InspectorPanel
    EditorPanel <|-- HierarchyPanel
```

The SDL callbacks in [[Application Lifecycle]] call the public methods on [[Application]]. It calls virtual hooks on [[EditorApplication]]. Its [[EditorPanel]] collection owns [[ViewportPanel]], [[ConsolePanel]] and [[ProfilerPanel]] among others. The profiler owns [[ProfileHierarchy]]. [[DemoScene]] owns assets independently of the panels.

```mermaid
classDiagram
    direction LR
    Application *-- GraphicsContext
    GraphicsContext <|-- VulkanContext
    VulkanContext *-- VulkanDevice
    VulkanContext *-- VulkanSwapchain
    VulkanContext *-- VulkanSwapchainRenderPass
    VulkanContext *-- VulkanPipeline
    VulkanContext *-- VulkanImGuiRenderer
    UIRenderer <|-- VulkanImGuiRenderer
    VulkanContext *-- "2" VulkanFrameResource
    VulkanContext *-- "2" VulkanRenderTarget
    VulkanRenderTarget *-- VulkanFramebuffer
    Framebuffer <|-- VulkanFramebuffer
    VulkanRenderTarget *-- VulkanTexture2D
    Texture2D <|-- VulkanTexture2D
    VulkanTexture2D *-- VulkanImage
    VulkanPipeline ..> VulkanShader
    Shader <|-- VulkanShader
```

Each frame slot has a matching target. [[Scene Target Resize]] can replace one target while the other remains in use. Slot count is independent of swapchain image count. [[VulkanContext]] also owns a [[VulkanFramebuffer]] for each main image. See [[VulkanRenderTarget]], [[VulkanFrameResource]], [[VulkanPipeline]] and [[VulkanImGuiRenderer]]. The mesh and material class chart is in [[Asset Pipeline]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)

## ECS class relationships

[[ECS Ownership and Lifetimes]] contains the implemented ECS class diagram. [[Registry]] owns component pools. [[EditContext]] and [[EntityCommandBuffer]] borrow the registry. [[ComponentHandle]] and [[DeferredComponent]] provide weak temporary access.
