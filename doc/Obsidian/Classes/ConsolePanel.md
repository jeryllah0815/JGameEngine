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

# ConsolePanel

[[EditorPanel]] displaying a snapshot from [[Logger]]. Severity controls text color. The Log Level combo and text filter both constrain visible rows. Auto-scroll follows the bottom when the user was already there.

| Action | Result |
| --- | --- |
| Click or Ctrl-click | Replace selection or toggle one message |
| Shift-click | Select the visible range from a valid anchor |
| Ctrl+Shift-click | Add the visible range |
| Copy visible | Copy rows matching the current filters |
| Copy selected or Ctrl+C | Copy selected message text in log order, including selected rows hidden by filters |
| Clear | Clear recent messages, selected IDs and range anchor |

The shortcut requires console focus and no active text input. Stable IDs avoid selecting a different row after the oldest message expires. Closing the panel preserves the logger. Use the Window menu in [[EditorApplication]] to reopen it. See [[Milestone Checks]].

## Source

- [editor/src/Panels/ConsolePanel.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ConsolePanel.h)
- [editor/src/Panels/ConsolePanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/editor/src/Panels/ConsolePanel.cpp)
