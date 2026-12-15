#pragma once

#include "Debug/Assert.h"
#include "Math/MatrixFunctions.h"

namespace Core
{
    class PerspectiveCamera
    {
    public:
        void SetView(
            const Math::Vec3& position,
            const Math::Vec3& target,
            const Math::Vec3& up)
        {
            m_Position = position;
            m_View = Math::CreateLookAt(position, target, up);
        }

        void SetPerspective(
            float verticalFOVRadians,
            float aspectRatio,
            float nearPlane,
            float farPlane)
        {
            ENGINE_CORE_ASSERT(
                verticalFOVRadians > 0.0f &&
                verticalFOVRadians < Math::ToRadians(180.0f) &&
                aspectRatio > 0.0f &&
                nearPlane > 0.0f &&
                farPlane > nearPlane,
                "Invalid perspective camera parameters!");

            m_Projection = Math::CreatePerspectiveZeroToOne(
                verticalFOVRadians,
                aspectRatio,
                nearPlane,
                farPlane);
        }

        const Math::Mat4& GetView() const { return m_View; }
        const Math::Mat4& GetProjection() const { return m_Projection; }
        const Math::Vec3& GetPosition() const { return m_Position; }
    private:
        Math::Vec3 m_Position{0.0f};
        Math::Mat4 m_View{1.0f};
        Math::Mat4 m_Projection{1.0f};
        
    };
}