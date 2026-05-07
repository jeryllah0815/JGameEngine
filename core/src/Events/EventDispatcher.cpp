#include "pch.h"
#include "EventDispatcher.h"

namespace Core
{
    ListenerID EventDispatcher::Subscribe(EventType type, EventCallback callback)
    {
        ListenerID id = m_nextID++; 
        m_listeners[type].push_back({id, callback});
        return id;
    }

    void EventDispatcher::Unsubscribe(EventType type, ListenerID listenerID)
    {
        auto& listeners = m_listeners[type];
        listeners.erase(
            std::remove_if(
                listeners.begin(),
                listeners.end(), 
                [listenerID](const Listener& listener) {
                    return listener.id == listenerID;
                }
            ),
        listeners.end());
    }

    void EventDispatcher::Dispatch(Event& event)
    {
        auto it = m_listeners.find(event.type);

        // If no listeners, return early
        if (it == m_listeners.end()) return;

        for (auto& listener : it->second) {
            if (event.handled) break;
            listener.callback(event);
        }
    }
}