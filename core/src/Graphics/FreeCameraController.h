#pragma once

#include <utility>
#include <vector>

#include "Core/base.h"
#include "Core/WindowHandle.h"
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
        
        void Update(PerspectiveCamera& camera, float deltaTimeSeconds);
        void SetInputEnabled(bool enabled);
        void SetInputWindow(WindowHandle window);
        void StartMouseLook();

        bool IsMouseLookActive() const;

        FreeCameraController(const FreeCameraController&) = delete;
        FreeCameraController& operator=(const FreeCameraController&) = delete;
        FreeCameraController(FreeCameraController&&) = delete;
        FreeCameraController& operator=(FreeCameraController&&) = delete;
    private:
        void OnEvent(Event& event);
        void SetMouseLookActive(bool enabled);
        void UpdateLook(PerspectiveCamera& camera);
    private:
        WindowHandle m_Window;
        EventDispatcher& m_Dispatcher;

        std::vector<std::pair<EventType, ListenerID>> m_Subscriptions;
        bool m_InputEnabled = true;
        float m_MovementSpeed = 3.0f;
        float m_MouseSensitivity = 0.1f;
    };
}