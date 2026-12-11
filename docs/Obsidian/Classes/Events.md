---
type: class
status: implemented
subsystem: events
source_commit: e66743dfb552497bbb4e1f706721a7772c691171
tags:
  - class
  - events
---

# Events

The event hierarchy carries application notifications into [[EventDispatcher]]. `Core::Event` has an `EventType`, a mutable `handled` flag initially false, and a virtual destructor.

## Defined hierarchy

```mermaid
classDiagram
    Event <|-- KeyEvent
    KeyEvent <|-- KeyPressedEvent
    KeyEvent <|-- KeyReleasedEvent
    Event <|-- MouseButtonEvent
    MouseButtonEvent <|-- MouseButtonPressedEvent
    MouseButtonEvent <|-- MouseButtonReleasedEvent
    class Event {
        EventType type
        bool handled
    }
    class KeyEvent {
        KeyCode keycode
    }
    class KeyPressedEvent {
        int repeatCount
    }
    class MouseButtonEvent {
        MouseCode button
    }
```

These are related types in this single note. `KeyPressedEvent::repeatCount` currently stores SDL's repeat flag passed by [[Application]], rather than an accumulated number of repetitions.

## Defined versus emitted

The enum includes `WindowClose`, `WindowResize`, `WindowFocus`, `WindowLostFocus`, key press/release, and mouse-button press/release. Current application translation emits close, lost-focus, key, and button events. Resize requests go straight to [[GraphicsContext]], mouse motion goes to [[Input]], and the defined `WindowFocus` value is not emitted by the current switch.

A callback marks an event handled to stop later callbacks. Events and callbacks are synchronous; see [[EventDispatcher]] for snapshot and reentrancy semantics, and [[Event System]] for the complete route.

## Source

- `core/src/Events/Events.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/Events.h)
- `core/src/Events/KeyEvents.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/KeyEvents.h)
- `core/src/Events/MouseEvents.h` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Events/MouseEvents.h)
- `core/src/Core/Application.cpp` — [source](https://github.com/jeryllah0815/JGameEngine/blob/e66743dfb552497bbb4e1f706721a7772c691171/core/src/Core/Application.cpp)
