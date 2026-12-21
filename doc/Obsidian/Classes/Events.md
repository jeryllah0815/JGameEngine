---
type: class
status: implemented
subsystem: events
source_commit: e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b
tags:
  - jgameengine
  - events
  - class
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

These are related types in this single note. `KeyPressedEvent::repeatCount` currently stores SDL's repeat flag passed by [[Application]] as a single value.

## Defined versus emitted

The enum includes `WindowClose`, `WindowResize`, `WindowFocus`, `WindowLostFocus`, key press/release, and mouse-button press/release. Current application translation emits close, lost-focus, key, and button events. Resize requests go straight to [[GraphicsContext]], mouse motion goes to [[Input]], and the defined `WindowFocus` value is not emitted by the current switch.

A callback marks an event handled to stop later callbacks. Events and callbacks are synchronous. See [[EventDispatcher]] for snapshot and reentrancy semantics, and [[Event System]] for the complete route.

## Source

- [core/src/Events/Events.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Events/Events.h)
- [core/src/Events/KeyEvents.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Events/KeyEvents.h)
- [core/src/Events/MouseEvents.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Events/MouseEvents.h)
- [core/src/Core/Application.h](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.h)
- [core/src/Core/Application.cpp](https://github.com/jeryllah0815/JGameEngine/blob/e027579d0c0cb4d3f9aeb7715ead6ed54f089f8b/core/src/Core/Application.cpp)
