#pragma once
#include "Core/base.h"
#include "Events.h"
#include "Core/MouseCodes.h"

namespace Core
{
    struct MouseButtonEvent : public Event
    {
        MouseCode button;

        MouseButtonEvent(EventType type, MouseCode button)
            : Event(type)
            , button(button)
        {
        }
    };

    struct MouseButtonPressedEvent : public MouseButtonEvent
    {
        MouseButtonPressedEvent(MouseCode button)
            : MouseButtonEvent(EventType::MouseButtonPressed, button)
        {
        }
    };

    struct MouseButtonReleasedEvent : public MouseButtonEvent
    {
        MouseButtonReleasedEvent(MouseCode button)
            : MouseButtonEvent(EventType::MouseButtonReleased, button)
        {
        }
    };
}
