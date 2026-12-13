#pragma once

#include "Math/Math.h"

namespace Core
{
    class Mesh;

    struct DrawCommand
    {
        const Mesh* Geometry = nullptr;
        Math::Mat4 Model{1.0f};
    };
}