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
            : Event(type)
            , keycode(keycode)
        {
        }
    };

    struct KeyPressedEvent : public KeyEvent
    {
        bool isRepeat;

        KeyPressedEvent(KeyCode keycode, bool isRepeat)
            : KeyEvent(EventType::KeyPressed, keycode)
            , isRepeat(isRepeat)
        {
        }
    };

    struct KeyReleasedEvent : public KeyEvent
    {
        KeyReleasedEvent(KeyCode keycode)
            : KeyEvent(EventType::KeyReleased, keycode)
        {
        }
    };
}
