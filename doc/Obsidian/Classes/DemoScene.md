---
type: class
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - class
---

# DemoScene

The editor’s sample content owns one [[Mesh]], two [[Texture2D]] instances, two materials and two draw commands. Both draws use the same horse. Their normal strengths are 1 and 2, with specular strength 0.15 and shininess 16. The comparison isolates the effect of the normal map.

`Update` uses elapsed steady-clock time for rotation at 90 degrees per second. A common centering transform and scale of 0.005 precede rotation. X translations of −2 and +1 separate the models. [[EditorApplication]] returns the persistent [[DrawCommand]] array as a span.

For another asset, revisit the centering transform, scale and camera framing. See [[Asset Pipeline]] and [[Math and Coordinates]].

The named scope `DemoScene::Update` appears under the application update in [[ProfilerPanel]]. See [[CPU Profiling]] for adding similar scopes.

The proposed [[Hybrid ECS]] uses this scene as a visual baseline. [[Scene Graph]] describes how to move both horses through one parent transform.

## Source

- [editor/src/DemoScene.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.h)
- [editor/src/DemoScene.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/DemoScene.cpp)
