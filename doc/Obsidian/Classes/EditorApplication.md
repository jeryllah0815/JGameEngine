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

# EditorApplication

`editor/src/Editor.cpp` contains both `main` and this [[Application]] subclass. `OnInit` creates [[DemoScene]], configures the camera and registers four panels. The vector owns each [[EditorPanel]]. A separate pointer borrows [[ViewportPanel]] for input coordination.

The Window menu toggles panel visibility. After drawing the dockspace and panels, the editor forwards the target window, input permission and mouse-look request to the runtime. `OnShutdown` clears panels, nulls the cached pointer and releases the scene.

See [[Editor and Docking]], [[Class Relationships]] and [[ConsolePanel]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Editor.cpp)
