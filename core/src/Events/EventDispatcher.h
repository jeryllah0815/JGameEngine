#pragma once
#include <functional>
#include <vector>
#include <unordered_map>

#include "Events.h"
#include "Core/base.h"

namespace Core
{
    using ListenerID = size_t;
    class EventDispatcher
    {
    public:
        using EventCallback = std::function<void(Event&)>;
        
        struct Listener {
            ListenerID id;
            EventCallback callback;
            bool active = true;
        };

        ListenerID Subscribe(EventType type, EventCallback callback);
        void Unsubscribe(EventType type, ListenerID listenerID);

        void Dispatch(Event& event);

    private:
        std::unordered_map<EventType, std::vector<Shared<Listener>>> m_Listeners;
        ListenerID m_NextID = 0;
    };
}