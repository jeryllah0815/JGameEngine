---
type: class
status: implemented
subsystem: editor
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - editor
  - class
  - sdl
---

# EditorApplication

`editor/src/Editor.cpp` defines this [[Application]] subclass and the four SDL main callbacks. `SDL_AppInit` creates the editor and stores its pointer in `appstate`. `SDL_AppQuit` reclaims it. See [[Application Lifecycle]]. `OnInit` creates the ImPlot context and [[DemoScene]], configures the camera and registers five panels including [[ProfilerPanel]]. The vector owns each [[EditorPanel]]. A separate pointer borrows [[ViewportPanel]] for input coordination.

The Window menu toggles panel visibility. After drawing the dockspace and panels, the editor forwards the target window, input permission and mouse-look request to the runtime. `OnShutdown` clears panels, nulls the cached pointer and releases the scene before destroying the ImPlot context.

See [[Editor and Docking]], [[Class Relationships]] and [[ConsolePanel]].

## Source

- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
