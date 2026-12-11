---
type: system
status: implemented
subsystem: events
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - system
  - events
  - input
---

# Event System

SDL events enter through [[Application]], which updates [[Input]] and creates stack-allocated [[Events]]. [[EventDispatcher]] immediately delivers them to registered callbacks.

```mermaid
flowchart TD
    SDL[SDL event queue] --> Poll[Application event handling]
    Poll --> Key[Key or mouse button event]
    Key --> State[Update Input state]
    State --> Event[Construct engine Event]
    Event --> Dispatch[EventDispatcher snapshot]
    Dispatch --> Callback[Active callbacks until handled]
    Poll --> Focus[Focus lost]
    Focus --> Reset[Reset pressed Input state]
    Reset --> Lost[Dispatch WindowLostFocus]
    Poll --> Resize[Pixel size changed]
    Resize --> Request[GraphicsContext RequestResize]
    Poll --> Motion[Mouse motion]
    Motion --> Position[Update Input position]
```

## Translation table

| SDL event | State update | Engine action |
|---|---|---|
| Quit | None | Dispatch `WindowClose`; the application's subscriber stops the loop. |
| Key down/up | Update physical-key state | Dispatch key pressed/released. |
| Mouse button down/up | Update button state | Dispatch button pressed/released. |
| Mouse motion | Update cursor position | No engine event is emitted yet. |
| Pixel-size change | None | Call [[GraphicsContext]] `RequestResize()` directly. |
| Focus lost | Clear all pressed keys/buttons | Dispatch `WindowLostFocus` afterward. |

## Dispatch guarantees

Listeners execute synchronously in subscription order. Unsubscribing marks the shared listener record inactive, including records already present in an in-progress snapshot. A listener added during dispatch is excluded from that snapshot; recursive dispatch sees the latest registry. Setting `handled` stops the remaining callbacks for that event.

The queue is drained on the application thread. Minimized windows use a 100 ms event wait followed by queue draining, while drawing is skipped. No worker-thread event bus, event replay, or queued engine-event ownership is implemented.

[[Window]] stores a dispatcher pointer but does not currently emit these events itself. See [[Application Lifecycle]] and [[Swapchain Recreation]] for effects on rendering.

## Source

- `core/src/Core/Application.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
- `core/src/Events/EventDispatcher.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/EventDispatcher.cpp)
- `core/src/Events/Events.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/Events.h)
- `core/src/Core/Input.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Input.cpp)
