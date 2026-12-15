#include "DemoScene.h"

#include <cmath>

#include "Graphics/GraphicsContext.h"
#include "Graphics/ImageLoader.h"
#include "Graphics/MeshLoader.h"
#include "Graphics/MeshProcessing.h"
#include "Math/MatrixFunctions.h"

namespace Editor
{
    namespace Math = Core::Math;

    DemoScene::DemoScene(Core::GraphicsContext& context)
    {
        m_AnimStartTime = std::chrono::steady_clock::now();

        auto meshData = Core::MeshLoader::LoadOBJ("assets/models/horse.obj");
        Core::MeshProcessing::GenerateTangents(meshData);
        m_Mesh = context.CreateMesh(meshData);

        const auto colorImage = Core::ImageLoader::LoadRGBA8("assets/textures/Horse.tga");
        m_ColorTexture = context.CreateTexture2D(colorImage);
        const auto normalImage = Core::ImageLoader::LoadRGBA8("assets/textures/Horse_NP.tga");
        m_NormalTexture = context.CreateTexture2D(normalImage, Core::TextureColorSpace::Linear);

        Core::MaterialProperties properties{};
        properties.SpecularStrength = 0.15f;
        properties.Shininess = 16.0f;
        properties.NormalStrength = 1.0f;

        m_Material = context.CreateMaterial(
            *m_ColorTexture,
            *m_NormalTexture,
            properties);
        
        auto comparisonProperties = properties;
        comparisonProperties.NormalStrength = 2.0f;

        m_ComparisonMaterial = context.CreateMaterial(
            *m_ColorTexture,
            *m_NormalTexture,
            comparisonProperties);

        m_DrawCommands[0] = {
            m_Mesh.get(),
            m_Material.get(),
            Math::Mat4{1.0f}
        };

        m_DrawCommands[1] = {
            m_Mesh.get(),
            m_ComparisonMaterial.get(),
            Math::Mat4{1.0f}
        };
    }

    DemoScene::~DemoScene() = default;

    void DemoScene::Update(float deltaTimeSeconds)
    {
        const auto now = std::chrono::steady_clock::now();

        const double elapsedSeconds = std::chrono::duration<double>(now - m_AnimStartTime).count();

        const float angle = Math::ToRadians(static_cast<float>(std::fmod(elapsedSeconds * 90.0, 360.0)));

        const Math::Mat4 centerToOrigin = Math::CreateTranslation(Math::Vec3{0.0f, -121.3844f, -2.9554f});

        const Math::Mat4 scale = Math::CreateScale(Math::Vec3{0.005f});

        const Math::Mat4 model =
            Math::CreateRotationY(angle) *
            scale *
            centerToOrigin;

        m_DrawCommands[0].Model = Math::CreateTranslation(Math::Vec3{-2.0f, 0.0f, 0.0f}) * model;
        m_DrawCommands[1].Model = Math::CreateTranslation(Math::Vec3{1.0f, 0.0f, 0.0f}) * model;
    }
}