---
type: class
status: implemented
subsystem: profiling
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - profiling
  - class
  - editor
---

# ProfilerPanel

A dockable [[EditorPanel]] that reads [[ProfileHistory]] during `BuildUI`. [[EditorApplication]] creates the ImPlot context before registering panels and destroys it after releasing them. With internal recording compiled out the panel displays an enablement hint.

| Action | Result |
| --- | --- |
| Hover a sample | Inspect its frame number and duration |
| Click and drag over samples | Pause internal capture and scrub the selected frame |
| Mouse wheel | Zoom around the pointer. Pause for horizontal exploration |
| Shift + left drag | Pan a zoomed view without selecting a sample |
| Auto Y | Fit the upper bound to at least 20 ms or 110% of the highest retained sample. Disable for manual vertical zoom |
| Reset view | Restore the full horizontal range and fit the vertical range |
| Resume | Clear selection, reset the view and follow the newest sample |
| Clear | Empty history and selection. Pause first to keep it empty |

The right edge stays at history slot 299 during live capture. The reference lines mark 16.67 ms at 60 FPS and 8.33 ms at 120 FPS. They are time budgets. A spike above a line means the measured CPU interval exceeded that budget.

## Panel responsibilities

- `OnDraw` handles the toolbar, selection and frame summary. It temporarily sets ImPlot's pan modifier to Shift, then restores it.
- `DrawFrameGraph` plots durations and pauses [[ProfileRecorder]] when a sample is clicked.
- `DrawHierarchy` builds [[ProfileHierarchy]] for the chosen frame. The recursive row helper displays shortened labels, retaining full signatures for ImGui IDs and tooltips.

Closing the panel skips UI work. The recorder can keep collecting history. See [[CPU Profiling]] for controls, [[Window Performance]] for a resize sample and [[Editor and Docking]] for visibility.

## Source

- [editor/src/Panels/ProfilerPanel.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ProfilerPanel.h)
- [editor/src/Panels/ProfilerPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Panels/ProfilerPanel.cpp)
- [editor/src/Editor.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/editor/src/Editor.cpp)
