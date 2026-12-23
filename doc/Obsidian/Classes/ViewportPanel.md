---
type: class
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - class
  - windowing
---

# ViewportPanel

The panel borrows [[GraphicsContext]]. It converts available ImGui units to pixels using the hosting viewport’s framebuffer scale, queues a resize, then fits the current scene image into the available region. [[UIRenderer]] turns the texture into an ImGui ID. This frame’s `PrepareFrame` has already run, so the request affects a later frame. [[Scene Target Resize]] traces both slots.

## Interaction contract

Right-click must begin over the image. A valid [[WindowHandle]] is required. Open popups or text input block activation. Existing capture can continue after the cursor leaves the image. `OnHidden` clears the target and interaction flags.

[[EditorApplication]] transfers this state to [[FreeCameraController]]. If the image has the wrong aspect, compare the panel size and actual texture in [[Offscreen Rendering]]. Use [[Window Performance]] to separate a panel resize from [[Swapchain Recreation]].

## Source

- [editor/src/Panels/ViewportPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.h)
- [editor/src/Panels/ViewportPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ViewportPanel.cpp)
