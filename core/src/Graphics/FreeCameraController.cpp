#include "pch.h"
#include "FreeCameraController.h"

#include <cmath>

#include "Debug/Assert.h"
#include "Core/Input.h"
#include "Core/Window.h"
#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"
#include "Math/VectorFunctions.h"
#include "PerspectiveCamera.h"

namespace Core
{
    FreeCameraController::FreeCameraController(
    Window& window,
    EventDispatcher& dispatcher)
    : m_Window(window),
      m_Dispatcher(dispatcher)
    {
        m_Subscriptions.reserve(4);

        for (const EventType type : {
            EventType::MouseButtonPressed,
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
        Input::BeginFrame();
    }

    void FreeCameraController::OnEvent(Event& event)
    {
        switch (event.type)
        {
            case EventType::MouseButtonPressed:
            {
                const auto& mouseEvent =
                    static_cast<const MouseButtonPressedEvent&>(event);

                if (mouseEvent.button == Mouse::Right &&
                    m_Window.HasInputFocus())
                {
                    SetMouseLookActive(true);
                }

                break;
            }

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
    };
}