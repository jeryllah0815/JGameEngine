#pragma once

#include "Math.h"

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/trigonometric.hpp>

namespace Core::Math
{
    inline float ToRadians(float degrees)
    {
        return glm::radians(degrees);
    }
    inline Mat4 CreateRotationZ(float angleRadians)
    {
        return glm::rotate(Mat4{1.0f}, angleRadians, Vec3{0.0f, 0.0f, 1.0f});
    }
    inline Mat4 CreateLookAt(const Vec3& position, const Vec3& target, const Vec3& up)
    {
        return glm::lookAtRH(position, target, up);
    }
    inline Mat4 CreatePerspectiveZeroToOne(float verticalFOVRadians, float aspectRatio, float nearPlane, float farPlane)
    {
        return glm::perspectiveRH_ZO(verticalFOVRadians, aspectRatio, nearPlane, farPlane);
    }
    inline Mat4 CreateRotationY(float angleRadian)
    {
        return glm::rotate(Mat4{1.0f}, angleRadian, Vec3{0.0f, 1.0f, 0.0f});
    }
    inline Mat4 CreateTranslation(const Vec3& translation)
    {
        return glm::translate(Mat4{1.0f}, translation);
    }
    inline Mat4 CreateScale(const Vec3& scale)
    {
        return glm::scale(Mat4{1.0f}, scale);
    }
}
