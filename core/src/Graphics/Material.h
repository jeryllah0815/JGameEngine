#pragma once

namespace Core
{
    struct MaterialProperties
    {
        float SpecularStrength = 0.5f;
        float Shininess = 32.0f;
        float NormalStrength = 1.0f;
    };

    class Material
    {
    public:
        virtual ~Material() = default;

        const MaterialProperties& GetProperties() const { return m_Properties; }

    protected:
        explicit Material(const MaterialProperties& properties)
            : m_Properties(properties)
        {
        }

    private:
        MaterialProperties m_Properties;
    };
}
