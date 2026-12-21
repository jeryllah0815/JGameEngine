#pragma once

#include "Math.h"

#include <glm/geometric.hpp>

namespace Core::Math
{
    inline float Dot(const Vec3& a, const Vec3& b)
    {
        return glm::dot(a, b);
    }
    inline Vec3 Normalize(const Vec3& vector)
    {
        return glm::normalize(vector);
    }
}
