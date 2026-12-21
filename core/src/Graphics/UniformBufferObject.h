#pragma once

#include "Math/Math.h"

namespace Core
{
    struct UniformBufferObject
    {
        alignas(16) Math::Mat4 View{1.0f};
        alignas(16) Math::Mat4 Projection{1.0f};

        alignas(16) Math::Vec4 LightDirectionAmbient{};
        alignas(16) Math::Vec4 LightIntensity{};

        alignas(16) Math::Vec4 CameraPosition{}; // vec4 because it keeps gpu layout straightforward
    };
}
