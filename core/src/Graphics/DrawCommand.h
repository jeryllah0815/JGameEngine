#pragma once

#include "Math/Math.h"

namespace Core
{
    class Mesh;
    class Material;

    struct DrawCommand
    {
        const Mesh* Geometry = nullptr;
        const Material* Surface = nullptr;
        Math::Mat4 Model{1.0f};
    };
}
