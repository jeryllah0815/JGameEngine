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
---

# ProfileHistory

[[ProfileRecorder]] publishes completed frames into two circular arrays. A frame entry stores its metadata and the first physical event slot. The event array is allocated on the first valid push.

| Limit | Effect |
| --- | --- |
| 300 frame entries | A full history evicts its oldest frame before appending |
| 65,536 shared event slots | An incoming frame can evict several old frames to fit |
| 4,096 recorded events per frame | At this rate only 16 full frames fit |

```mermaid
flowchart TD
    Push[Receive a completed frame] --> Fit{Free frame slot and enough event slots?}
    Fit -->|No| Drop[Release the oldest whole frame]
    Drop --> Fit
    Fit -->|Yes| Save[Save frame metadata and first event slot]
    Save --> Copy[Copy events and wrap at capacity]
    Copy --> Read[Expose the newest logical index]
```

## Address a sample

`GetFrame(0)` returns the oldest retained frame. The newest is at `count - 1` when nonempty. `GetEvent(i, j)` wraps the frame's first slot plus `j` modulo 65,536. Invalid lookups return null. Treat returned pointers as borrowed. Eviction can reuse their storage.

[[ProfilerPanel]] plots logical index `i` at `300 - count + i`. With three frames the points occupy slots 297, 298 and 299. A slot changes meaning while recording, so selection pauses capture. [[ProfileHierarchy]] keys its cache by frame number.

`Clear` resets the ring counters. Allocated storage and scope names survive. Clearing while live lets the current frame repopulate history at its end. See [[CPU Profiling]].

## Source

- [core/src/Debug/ProfileHistory.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Debug/ProfileHistory.h)
- [core/src/Debug/ProfileHistory.cpp](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Debug/ProfileHistory.cpp)
- [core/src/Debug/ProfileTypes.h](https://github.com/jeryllah0815/JGameEngine/blob/65919caa53016e43f2d040fc09d3c833cd3f4b57/core/src/Debug/ProfileTypes.h)
