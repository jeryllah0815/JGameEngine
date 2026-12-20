#pragma once

namespace Core
{
    enum class EventType
    {
        None = 0,
        WindowClose,
        WindowResize,
        WindowFocus,
        WindowLostFocus,
        KeyPressed,
        KeyReleased,
        MouseButtonPressed,
        MouseButtonReleased //, MouseMoved, MouseWheelScrolled
    };
    struct Event
    {
        EventType type;
        bool handled = false;

        Event(EventType type)
            : type(type)
        {
        }
        virtual ~Event() = default;
    };
} // namespace Core
