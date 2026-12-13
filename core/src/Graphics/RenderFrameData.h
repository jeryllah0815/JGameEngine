#pragma once

#include "Math/Math.h"

namespace Core
{
    struct RenderFrameData
    {
        Math::Mat4 Model{1.0f};
        Math::Mat4 View{1.0f};
        Math::Mat4 Projection{1.0f};
    };
}