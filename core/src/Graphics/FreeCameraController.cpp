#include "pch.h"
#include "FreeCameraController.h"

#include <cmath>
#include <algorithm>

#include "Debug/Assert.h"
#include "Core/Input.h"
#include "Core/Window.h"
#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"
#include "Math/VectorFunctions.h"
#include "Math/MatrixFunctions.h"
#include "Math/TrigonometricFunctions.h"
#include "PerspectiveCamera.h"

namespace Core
{
    FreeCameraController::FreeCameraController(
    Window& window,
    EventDispatcher& dispatcher)
    : m_Window(window.GetHandle()),
      m_Dispatcher(dispatcher)
    {
        m_Subscriptions.reserve(3);

        for (const EventType type : {
            EventType::MouseButtonReleased,
            EventType::KeyPressed,
            EventType::WindowLostFocus
        })
        {
            const ListenerID id = m_Dispatcher.Subscribe(
                type,
                [this](Event& event)
                {
                    OnEvent(event);
                });

            m_Subscriptions.emplace_back(type, id);
        }
    }

    FreeCameraController::~FreeCameraController()
    {
        for (const auto& [type, id] : m_Subscriptions)
            m_Dispatcher.Unsubscribe(type, id);

        SetMouseLookActive(false);
    }

    bool FreeCameraController::IsMouseLookActive() const
    {
        return m_Window.IsRelativeMouseModeEnabled();
    }

    void FreeCameraController::SetMouseLookActive(bool enabled)
    {
        m_Window.SetRelativeMouseMode(enabled);
        Input::ResetMouseDelta();
    }

    void FreeCameraController::SetInputWindow(WindowHandle window)
    {
        if(window.GetID() == m_Window.GetID())
            return;

        SetMouseLookActive(false);

        m_Window = window;
    }

    void FreeCameraController::OnEvent(Event& event)
    {
        switch (event.type)
        {
            case EventType::MouseButtonReleased:
            {
                const auto& mouseEvent =
                    static_cast<const MouseButtonReleasedEvent&>(event);

                if (mouseEvent.button == Mouse::Right)
                    SetMouseLookActive(false);

                break;
            }

            case EventType::KeyPressed:
            {
                const auto& keyEvent =
                    static_cast<const KeyPressedEvent&>(event);

                if (keyEvent.keycode == Key::Escape)
                    SetMouseLookActive(false);

                break;
            }

            case EventType::WindowLostFocus:
            {
                SetMouseLookActive(false);
                break;
            }

            default:
                break;
        }
    }

    void FreeCameraController::Update(PerspectiveCamera& camera, float deltaTimeSeconds)
    {
        ENGINE_CORE_ASSERT(
            std::isfinite(deltaTimeSeconds) && 
            deltaTimeSeconds >= 0.0f,
            "Camera delta time must be finite and nonnegative!");

        if (!m_Window.HasInputFocus())
        {
            if(IsMouseLookActive())
                SetMouseLookActive(false);

            return;
        }

        if (!m_InputEnabled || !IsMouseLookActive())
            return;

        UpdateLook(camera);
        
        const auto& view = camera.GetView();

        const Math::Vec3 right{
            view[0][0],
            view[1][0],
            view[2][0]
        };

        const Math::Vec3 forward{
            -view[0][2],
            -view[1][2],
            -view[2][2]
        };

        const Math::Vec3 cameraUp{
            view[0][1],
            view[1][1],
            view[2][1]
        };

        const Math::Vec3 worldUp{0.0f, 1.0f, 0.0f};

        Math::Vec3 direction{0.0f};

        if (Input::IsKeyPressed(Key::W))
            direction += forward;

        if (Input::IsKeyPressed(Key::S))
            direction -= forward;

        if (Input::IsKeyPressed(Key::D))
            direction += right;

        if (Input::IsKeyPressed(Key::A))
            direction -= right;

        if (Input::IsKeyPressed(Key::E))
            direction += worldUp;

        if (Input::IsKeyPressed(Key::Q))
            direction -= worldUp;

        const float lengthSquared = Math::Dot(direction, direction);

        if (lengthSquared <= 0.000001f)
            return;

        direction = Math::Normalize(direction);

        const Math::Vec3 displacement = direction * m_MovementSpeed * deltaTimeSeconds;

        const Math::Vec3 position = camera.GetPosition() + displacement;

        camera.SetView(
            position,
            position + forward,
            cameraUp
        );
    }

    void FreeCameraController::SetInputEnabled(bool enabled)
    {
        m_InputEnabled = enabled;

        if (!enabled && IsMouseLookActive())
            SetMouseLookActive(false);
    }

    void FreeCameraController::StartMouseLook()
    {
        if (!m_InputEnabled || 
            !m_Window.HasInputFocus() ||
            !Input::IsMouseButtonPressed(Mouse::Right))
        {
            return;
        }

        if (!IsMouseLookActive())
            SetMouseLookActive(true);
    }

    void FreeCameraController::UpdateLook(PerspectiveCamera& camera)
    {
        if (!IsMouseLookActive())
            return;

        const auto [deltaX, deltaY] = Input::GetMouseDelta();

        if (deltaX == 0.0f && deltaY == 0.0f)
            return;

        const auto& view = camera.GetView();

        const Math::Vec3 currentForward = Math::Normalize(
            Math::Vec3{
                -view[0][2],
                -view[1][2],
                -view[2][2]
            });

        float yaw = Math::Atan2(currentForward.z, currentForward.x);

        float pitch = Math::Asin(std::clamp(currentForward.y, -1.0f, 1.0f));

        yaw += Math::ToRadians(deltaX * m_MouseSensitivity);
        pitch -= Math::ToRadians(deltaY * m_MouseSensitivity);

        const float pitchLimit = Math::ToRadians(89.0f);

        pitch = std::clamp(pitch, -pitchLimit, pitchLimit);

        const float cosPitch = Math::Cos(pitch);

        const Math::Vec3 forward = Math::Normalize(
            Math::Vec3{
                cosPitch * Math::Cos(yaw),
                Math::Sin(pitch),
                cosPitch * Math::Sin(yaw)
            });

        const Math::Vec3 position = camera.GetPosition();

        camera.SetView(
            position,
            position + forward,
            Math::Vec3{0.0f, 1.0f, 0.0f});
    }
}