---
type: class
status: implemented
subsystem: editor
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - editor
  - class
---

# EditorPanel

`Draw` handles open state, first-use size and the ImGui Begin/End pair. An open, visible panel receives `OnDraw`. A closed, collapsed or otherwise hidden panel receives `OnHidden`. Keep widgets inside these hooks to avoid nested top-level windows.

[[EditorApplication]] owns [[ViewportPanel]], [[ConsolePanel]], [[ProfilerPanel]], Hierarchy and Inspector. The last two currently provide placeholder UI. [[Editor and Docking]] describes how to register a new panel.

## Source

- [editor/src/Panels/EditorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/EditorPanel.h)
- [editor/src/Panels/EditorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/EditorPanel.cpp)
- [editor/src/Panels/HierarchyPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/HierarchyPanel.h)
- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/InspectorPanel.h)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/InspectorPanel.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
