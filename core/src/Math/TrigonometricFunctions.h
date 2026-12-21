#pragma once

#include <cmath>

namespace Core::Math
{
    inline float Sin(float radians)
    {
        return std::sin(radians);
    }
    inline float Cos(float radians)
    {
        return std::cos(radians);
    }
    inline float Asin(float value)
    {
        return std::asin(value);
    }
    inline float Atan2(float y, float x)
    {
        return std::atan2(y, x);
    }
}
