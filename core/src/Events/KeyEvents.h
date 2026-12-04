#pragma once
#include "Core/base.h"
#include "Events.h"
#include "Core/KeyCodes.h"

namespace Core
{
    struct KeyEvent : public Event
    {
        KeyCode keycode;

        KeyEvent(EventType type, KeyCode keycode)
            : Event(type), keycode(keycode) {}
    };

    struct KeyPressedEvent : public KeyEvent
    {
        int repeatCount;

        KeyPressedEvent(KeyCode keycode, int repeatCount)
            : KeyEvent(EventType::KeyPressed, keycode), repeatCount(repeatCount) {}
    };

    struct KeyReleasedEvent : public KeyEvent
    {
        KeyReleasedEvent(KeyCode keycode)
            : KeyEvent(EventType::KeyReleased, keycode) {}
    };
}