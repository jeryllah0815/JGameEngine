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

# EditorApplication

`editor/src/Editor.cpp` contains both `main` and this [[Application]] subclass. `OnInit` creates the ImPlot context and [[DemoScene]], configures the camera and registers five panels including [[ProfilerPanel]]. The vector owns each [[EditorPanel]]. A separate pointer borrows [[ViewportPanel]] for input coordination.

The Window menu toggles panel visibility. After drawing the dockspace and panels, the editor forwards the target window, input permission and mouse-look request to the runtime. `OnShutdown` clears panels, nulls the cached pointer and releases the scene before destroying the ImPlot context.

See [[Editor and Docking]], [[Class Relationships]] and [[ConsolePanel]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Editor.cpp)
