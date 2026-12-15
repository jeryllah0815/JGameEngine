#pragma once

#include "Core/base.h"
#include "Events/EventDispatcher.h"

namespace Core
{
    class Window;
    class PerspectiveCamera;

    class CORE_API FreeCameraController
    {
    public:
        FreeCameraController(Window& window, EventDispatcher& dispatcher);
        ~FreeCameraController();
        
                FreeCameraController(const FreeCameraController&) = delete;
                FreeCameraController& operator=(const FreeCameraController&) = delete;
                FreeCameraController(FreeCameraController&&) = delete;
                FreeCameraController& operator=(FreeCameraController&&) = delete;

        void Update(PerspectiveCamera& camera, float deltaTimeSeconds);
        
        bool IsMouseLookActive() const;
    private:
        void OnEvent(Event& event);
        void SetMouseLookActive(bool enabled);
        void UpdateLook(PerspectiveCamera& camera);
    private:
        Window& m_Window;
        EventDispatcher& m_Dispatcher;

        std::vector<std::pair<EventType, ListenerID>> m_Subscriptions;
        float m_MovementSpeed = 3.0f;
        float m_MouseSensitivity = 0.1f;
    };
}