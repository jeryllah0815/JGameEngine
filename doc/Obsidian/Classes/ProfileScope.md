---
type: class
status: implemented
subsystem: profiling
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - profiling
  - class
---

# ProfileScope

This non-copyable, non-movable guard pairs `BeginScope` in its constructor with `EndScope` in its destructor. A return from the middle of a function still closes the event. The guard holds the event index returned by [[ProfileRecorder]].

| Value | Meaning |
| --- | --- |
| `ScopeID` | Stable identifier for a registered label shared across calls |
| Event index | One invocation in this frame |
| `ParentIndex` | Enclosing invocation in the same frame |
| `NoParent` | Root marker, also returned when a scope cannot be recorded |

`ENGINE_PROFILE_FUNCTION()` uses the compiler's function name for the internal label. `ENGINE_PROFILE_SCOPE("name")` supplies a custom one. With both backends enabled these macros also create Tracy zones. Keep separate scopes in separate blocks. See [[CPU Profiling]] and [[ProfileHierarchy]].

## Source

- [core/src/Debug/ProfileScope.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/ProfileScope.h)
- [core/src/Debug/ProfileTypes.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/ProfileTypes.h)
- [core/src/Debug/Profiler.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/Profiler.h)
