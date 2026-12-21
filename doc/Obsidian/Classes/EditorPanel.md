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

# EditorPanel

`Draw` handles open state, first-use size and the ImGui Begin/End pair. An open, visible panel receives `OnDraw`. A closed, collapsed or otherwise hidden panel receives `OnHidden`. Keep widgets inside these hooks to avoid nested top-level windows.

[[EditorApplication]] owns [[ViewportPanel]], [[ConsolePanel]], Hierarchy and Inspector. The last two currently provide placeholder UI. [[Editor and Docking]] describes how to register a new panel.

## Source

- [editor/src/Panels/EditorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/EditorPanel.h)
- [editor/src/Panels/EditorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/EditorPanel.cpp)
- [editor/src/Panels/HierarchyPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/HierarchyPanel.h)
- [editor/src/Panels/HierarchyPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/HierarchyPanel.cpp)
- [editor/src/Panels/InspectorPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/InspectorPanel.h)
- [editor/src/Panels/InspectorPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/InspectorPanel.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Editor.cpp)
