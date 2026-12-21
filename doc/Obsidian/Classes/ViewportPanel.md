---
type: class
status: implemented
subsystem: editor
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - editor
  - class
---

# ViewportPanel

The panel borrows [[GraphicsContext]]. It converts available ImGui units to pixels using the hosting viewport’s framebuffer scale, queues a resize, then fits the current scene image into the available region. [[UIRenderer]] turns the texture into an ImGui ID.

## Interaction contract

Right-click must begin over the image. A valid [[WindowHandle]] is required. Open popups or text input block activation. Existing capture can continue after the cursor leaves the image. `OnHidden` clears the target and interaction flags.

[[EditorApplication]] transfers this state to [[FreeCameraController]]. If the image has the wrong aspect, follow [[Swapchain Recreation]] and [[Offscreen Rendering]].

## Source

- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ViewportPanel.cpp)
