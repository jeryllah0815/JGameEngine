#include "pch.h"
#include "FreeCameraController.h"

#include <cmath>

#include "Core/Input.h"
#include "Debug/Assert.h"
#include "PerspectiveCamera.h"
#include "Math/VectorFunctions.h"

namespace Core
{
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