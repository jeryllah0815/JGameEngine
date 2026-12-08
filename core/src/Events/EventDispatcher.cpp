#include "pch.h"
#include "EventDispatcher.h"

#include <algorithm>
#include <utility>

namespace Core
{
    ListenerID EventDispatcher::Subscribe(EventType type, EventCallback callback)
    {
        const ListenerID id = m_nextID++; 
        m_listeners[type].push_back(CreateShared<Listener>(id, std::move(callback)));
        return id;
    }

    void EventDispatcher::Unsubscribe(EventType type, ListenerID listenerID)
    {
        auto it = m_listeners.find(type);

        if (it == m_listeners.end())
            return;

        auto& listeners = it->second;
        
        std::erase_if(listeners, [listenerID](const auto& listener)
        {
            if (listener->id != listenerID)
                return false;

            listener->active = false;
            return true;
        });

        if (listeners.empty())
            m_listeners.erase(it);
    }

    void EventDispatcher::Dispatch(Event& event)
    {
        auto it = m_listeners.find(event.type);
        
        // If no listeners, return early
        if (it == m_listeners.end()) return;

        const auto snapshot = it->second;
        for (const auto& listener : snapshot) {
            if (event.handled) 
                break;

            if (listener->active)
                listener->callback(event);
        }
    }
}