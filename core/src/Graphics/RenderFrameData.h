#pragma once

#include "Math/Math.h"

namespace Core
{
    struct RenderFrameData
    {
        Math::Mat4 View{1.0f};
        Math::Mat4 Projection{1.0f};

        Math::Vec3 LightDirection{-0.5f, -1.0f, -0.3f};
        float AmbientStrength = 0.15f;

        Math::Vec3 LightColor{1.0f};
        float LightIntensity = 1.0f;

        Math::Vec3 CameraPosition{1.5f, 1.0f, 3.5f};
    };
}
