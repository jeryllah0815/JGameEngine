#pragma once

#include "Core/base.h"

namespace Core
{
    class PerspectiveCamera;

    class CORE_API FreeCameraController
    {
    public:
        void Update(PerspectiveCamera& camera, float deltaTimeSeconds);

    private:
        float m_MovementSpeed = 3.0f;
    };
}