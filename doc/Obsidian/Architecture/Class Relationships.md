---
type: diagram
status: implemented
subsystem: architecture
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - diagram
  - architecture
---

# Class Relationships

The diagrams show the implemented C++ relationships. A filled diamond means the class owns the C++ wrapper through a member or `Unique<T>`. A dashed arrow means a call, lookup, or borrowed reference. Inheritance uses the hollow triangle. Vulkan handle cleanup has additional rules documented in [[Resource Ownership]].

## Runtime and abstraction boundaries

```mermaid
classDiagram
    class Application {
        +Init()
        +Run()
        -HandleEvent()
        -DrawFrame()
    }
    class Window {
        +GetSDLWindow()
    }
    class Input {
        <<static state>>
        +ResetPressedState()
    }
    class EventDispatcher {
        +Subscribe()
        +Unsubscribe()
        +Dispatch()
    }
    class GraphicsContext {
        <<interface>>
        +Init()
        +SwapBuffers()
        +Shutdown()
        +RequestResize()
    }
    class VulkanContext
    class Renderer {
        <<API selection>>
        +GetAPI()
        +SetAPI()
    }
    class RendererAPI {
        <<enumeration>>
        None
        Vulkan
    }
    Application *-- Window : owns
    Application *-- EventDispatcher : owns
    Application *-- GraphicsContext : owns
    Application ..> Input : updates state
    Application ..> Renderer : selects Vulkan
    Window ..> EventDispatcher : borrowed pointer, currently unused
    GraphicsContext <|-- VulkanContext
    GraphicsContext ..> Renderer : factory selection
    Renderer ..> RendererAPI
```

[[Application]] polls SDL and updates [[Input]] before dispatching [[Events]] through [[EventDispatcher]]. [[Window]] wraps the SDL window; it does not perform event polling or dispatch. [[Renderer]] stores the [[RendererAPI]] selection, while [[GraphicsContext]] is the abstract interface implemented by [[VulkanContext]]. See [[Application Lifecycle]] and [[API Boundaries]].

## Vulkan resource classes

```mermaid
classDiagram
    class GraphicsContext
    class VulkanContext
    class VulkanDevice
    class VulkanValidator
    class VulkanSwapChain
    class VulkanPipeline
    class VulkanFramebuffer
    class Framebuffer {
        <<interface>>
    }
    class VulkanFrameResource
    class VulkanCommandBuffer
    class VulkanBuffer
    class VulkanShader
    class Shader {
        <<interface>>
    }
    GraphicsContext <|-- VulkanContext
    Framebuffer <|-- VulkanFramebuffer
    Shader <|-- VulkanShader
    VulkanContext *-- VulkanDevice : member
    VulkanContext *-- VulkanValidator : member
    VulkanContext *-- VulkanSwapChain : member
    VulkanContext *-- VulkanPipeline : member
    VulkanContext *-- VulkanFramebuffer : one per swapchain image
    VulkanContext *-- VulkanFrameResource : two frame slots
    VulkanContext *-- VulkanBuffer : vertex and index buffers
    VulkanContext ..> VulkanShader : temporary pipeline-creation shader
    VulkanContext ..> Window : borrowed
    VulkanSwapChain ..> VulkanDevice : borrowed wrapper
    VulkanSwapChain ..> Window : borrowed
    VulkanFrameResource *-- VulkanCommandBuffer : one per slot
    VulkanFrameResource *-- VulkanBuffer : uniform buffer
    VulkanPipeline ..> VulkanShader : creation input
```

[[VulkanDevice]], [[VulkanValidator]], [[VulkanSwapChain]], and [[VulkanPipeline]] are context members. The context owns a [[VulkanFramebuffer]] for each swapchain image and two [[VulkanFrameResource]] instances. Each frame resource owns its [[VulkanCommandBuffer]], uniform [[VulkanBuffer]], and synchronization/descriptor handles. The generic [[Framebuffer]] currently exposes dimensions; the concrete Vulkan framebuffer is constructed directly by the context.

[[VulkanShader]] implements [[Shader]] and produces shader modules consumed during pipeline creation. The temporary shader in `CreatePipeline()` can be destroyed after `VulkanPipeline::Init()` returns. There is no persistent shader member in `VulkanContext`.

## Data contracts

[[Vertex]] describes the CPU vertex layout consumed by [[VulkanPipeline]]. [[UniformBufferObject]] is copied into the frame's uniform buffer and read by `Basic.glsl`. [[Vulkan Utility]] performs staged transfers using temporary command buffers. [[Vulkan Structs]] contains queue-family and surface-support data rather than resource-owning classes. See [[Descriptors and Uniforms]], [[Buffer Upload Flow]], and [[Vulkan Frame Flow]].

## Sources

- [`core/src/Core/Application.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.h)
- [`core/src/Graphics/Vulkan/VulkanContext.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanContext.h)
- [`core/src/Graphics/Vulkan/VulkanFrameResource.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanFrameResource.h)
- [`core/src/Graphics/Vulkan/VulkanPipeline.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/Vulkan/VulkanPipeline.h)
