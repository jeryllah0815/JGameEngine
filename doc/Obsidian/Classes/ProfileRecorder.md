---
type: class
status: implemented
subsystem: profiling
source_commit: d44530d69ce4ed846cde545cb7c73d968c7edb1f
tags:
  - jgameengine
  - profiling
  - class
  - diagram
---

# ProfileRecorder

[[Application]] calls `BeginFrameIfNeeded` from `HandleEvent` or a visible `Tick`. Its frame flag lets several event callbacks share one recording. The recorder uses `steady_clock` and stores offsets and durations in nanoseconds. [[ProfileScope]] opens and closes events on the active thread.

```mermaid
sequenceDiagram
    participant A as Application
    participant R as ProfileRecorder
    participant P as ProfilerPanel
    participant H as ProfileHistory
    alt First main-thread event
        A->>R: BeginFrame unless paused
        A->>A: Handle events
    else Visible tick with no events
        A->>R: BeginFrame unless paused
    end
    alt Shutdown or all windows hidden
        A->>R: Cancel any open frame
    else Visible
        A->>P: BuildUI draws an open panel
        P->>H: Read earlier completed frames
        opt Pause or select a sample
            P->>R: SetPaused and cancel active frame
        end
        A->>A: Update and DrawFrame
        A->>R: EndFrame
        opt Active with all scopes closed
            R->>H: Push frame and recorded events
        end
    end
```

## Recording invariants

- A single shared recording owns 4,096 event slots. Only the thread calling `BeginFrame` gets the active pointer. Worker scopes have no active recording. Concurrent calls to begin frames would share mutable storage.
- `BeginScope` stores the previous event index as the parent. `EndScope` restores it. An out-of-order close cancels the frame. An unclosed scope at frame end prevents publication.
- Once full, the recorder increments `DroppedEventCount` for each additional call. A balanced frame can still enter [[ProfileHistory]] with incomplete data.
- Pausing cancels the active frame. Resuming allows the next frame to start. Canceled frames can leave gaps in frame numbers.
- The registry owns strings in a deque and maps names to IDs under a mutex. Its lifetime allows [[ProfilerPanel]] to cache string views across history clears.

See [[CPU Profiling]] for instrumentation and [[Core Runtime]] for the visibility checks.

## Source

- [core/src/Debug/ProfileRecorder.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/ProfileRecorder.h)
- [core/src/Debug/ProfileRecorder.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/ProfileRecorder.cpp)
- [core/src/Debug/ProfileTypes.h](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Debug/ProfileTypes.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/d44530d69ce4ed846cde545cb7c73d968c7edb1f/core/src/Core/Application.cpp)
