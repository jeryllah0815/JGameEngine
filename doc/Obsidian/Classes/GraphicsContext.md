---
type: class
status: implemented
subsystem: rendering
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - jgameengine
  - rendering
  - class
---

# GraphicsContext

`Core::GraphicsContext` is the abstract graphics-backend lifecycle interface stored by [[Application]]. Its factory currently creates [[VulkanContext]], selected through [[Renderer]] and [[RendererAPI]].

## Interface

- `Init(Window*)`: initialize against a borrowed [[Window]].
- `SwapBuffers()`: execute a frame. The Vulkan implementation does acquisition, recording, submission, and presentation; the name covers more than a simple swap.
- `RequestResize()`: ask the backend to rebuild presentation resources.
- `Shutdown()`: release backend resources.
- Virtual default destructor and static `Create()` returning [[Core Types|Unique<GraphicsContext>]].

`Create()` throws `std::runtime_error` for an unsupported API. `VulkanContext`'s destructor invokes its own shutdown; the default base destructor does not call virtual shutdown on behalf of subclasses.

This interface is a lifecycle boundary, not a generic mesh/material renderer. See [[API Boundaries]], [[Application Lifecycle]], and [[Vulkan Frame Flow]].

## Source

- [`core/src/Graphics/GraphicsContext.h`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/GraphicsContext.h)
- [`core/src/Graphics/GraphicsContext.cpp`](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Graphics/GraphicsContext.cpp)
