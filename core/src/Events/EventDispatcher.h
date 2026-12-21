#pragma once

#include <cstddef>
#include <functional>
#include <vector>
#include <unordered_map>

#include "Core/base.h"
#include "Events.h"

namespace Core
{
    using ListenerID = std::size_t;

    class EventDispatcher
    {
    public:
        using EventCallback = std::function<void(Event&)>;

        ListenerID Subscribe(EventType type, EventCallback callback);
        void Unsubscribe(EventType type, ListenerID listenerID);

        void Dispatch(Event& event);

    private:
        struct Listener
        {
            ListenerID id;
            EventCallback callback;
            bool active = true;
        };

    private:
        std::unordered_map<EventType, std::vector<Shared<Listener>>> m_Listeners;
        ListenerID m_NextID = 0;
    };
}
