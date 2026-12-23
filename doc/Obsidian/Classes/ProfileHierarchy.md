---
type: class
status: implemented
subsystem: profiling
source_commit: 65919caa53016e43f2d040fc09d3c833cd3f4b57
tags:
  - jgameengine
  - profiling
  - class
  - diagram
  - editor
---

# ProfileHierarchy

[[ProfilerPanel]] owns this aggregation of one completed frame. Each [[ProfileScope]] invocation has an event index. `Build` maps the event's parent index to an existing row, then finds or creates a child with the same scope ID. Top-level events use a synthetic root at row zero.

```mermaid
flowchart TB
    subgraph Events[Recorded calls in order]
        U[Update 6 ms] --> A[Move 1 ms]
        U --> B[Move 2 ms]
        U --> C[Camera 1 ms]
    end
    subgraph Rows[Grouped rows]
        R[Update • total 6 ms • self 2 ms] --> M[Move • 2 calls • 3 ms]
        R --> K[Camera • 1 call • 1 ms]
    end
    U -.-> R
    A -.-> M
    B -.-> M
    C -.-> K
```

## Read the table

In a 10 ms frame, Update accounts for 60%. Its children account for 4 ms, leaving 2 ms of self time. Adding every row's total would count nested time twice.

- **Total** sums inclusive durations for calls grouped under the same parent row. A Move under another parent appears separately.
- **Self** subtracts direct child durations. Uninstrumented calls and waits remain. Dropped child events can inflate this number.
- **Calls** counts grouped invocations. **Frame %** divides total time by the entire frame duration.

The builder reuses row storage and skips rebuilding an unchanged frame number. Searching siblings is linear per event. Many distinct siblings under one parent can make a rebuild quadratic. Measure `ProfilerPanel::DrawHierarchy` before changing the lookup strategy. See [[ProfileHistory]] and [[CPU Profiling]].

## Source

- [editor/src/Panels/ProfileHierarchy.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ProfileHierarchy.h)
- [editor/src/Panels/ProfileHierarchy.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ProfileHierarchy.cpp)
- [editor/src/Panels/ProfilerPanel.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/editor/src/Panels/ProfilerPanel.cpp)
