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

# Class Relationships

Read `<|--` as inheritance, `*--` as ownership and `..>` as use. A pointer to a panel, texture or mesh may be borrowed. Follow [[Resource Ownership]] before changing destruction order.

```mermaid
classDiagram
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

[[Application]] calls virtual hooks on [[EditorApplication]]. Its [[EditorPanel]] collection owns [[ViewportPanel]], [[ConsolePanel]] and [[ProfilerPanel]] among others. The profiler owns [[ProfileHierarchy]]. [[DemoScene]] owns assets independently of the panels.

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

The two frame slots are independent of the swapchain image count. [[VulkanContext]] also owns a [[VulkanFramebuffer]] for each main image. See [[VulkanRenderTarget]], [[VulkanFrameResource]], [[VulkanPipeline]] and [[VulkanImGuiRenderer]]. The mesh and material class chart is in [[Asset Pipeline]].

## Source

- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Core/Application.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
- [core/src/Graphics/Vulkan/VulkanContext.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.h)
- [core/src/Graphics/Vulkan/VulkanContext.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanContext.cpp)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanRenderTarget.h)
- [core/src/Graphics/Vulkan/VulkanRenderTarget.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Graphics/Vulkan/VulkanRenderTarget.cpp)
- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/DemoScene.cpp)
