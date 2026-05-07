#pragma once
#include "base.h"
#include "Events.h"

namespace Core
{
    struct KeyEvent : public Event
    {
        int keycode;

        KeyEvent(EventType type, int keycode)
            : Event(type), keycode(keycode) {}
    };

    struct KeyPressedEvent : public KeyEvent
    {
        int repeatCount;

        KeyPressedEvent(int keycode, int repeatCount)
            : KeyEvent(EventType::KeyPressed, keycode), repeatCount(repeatCount) {}
    };

    struct KeyReleasedEvent : public KeyEvent
    {
        KeyReleasedEvent(int keycode)
            : KeyEvent(EventType::KeyReleased, keycode) {}
    };
}