#include "DemoScene.h"

#include <cmath>

#include "Debug/Profiler.h"
#include "Graphics/GraphicsContext.h"
#include "Graphics/ImageLoader.h"
#include "Graphics/MeshLoader.h"
#include "Graphics/MeshProcessing.h"
#include "Math/MatrixFunctions.h"
#include "Scene/Components/MeshRendererComponent.h"
#include "Scene/Components/TransformComponent.h"
#include "Scene/Components/NameComponent.h"

namespace Editor
{
    namespace Math = Core::Math;

    namespace
    {
        struct HorsePlacement
        {
            float X;
            const char* Name;
        };
    }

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

        m_Material = context.CreateMaterial(*m_ColorTexture, *m_NormalTexture, properties);

        auto comparisonProperties = properties;
        comparisonProperties.NormalStrength = 2.0f;

        m_ComparisonMaterial = context.CreateMaterial(*m_ColorTexture, *m_NormalTexture, comparisonProperties);

        m_DrawCommands.reserve(2);
        CreateHorse(-2.0f, "Horse A", *m_Material);
        CreateHorse(1.0f, "Horse B", *m_ComparisonMaterial);

        ExtractDrawCommands();
    }

    DemoScene::~DemoScene() = default;

    void DemoScene::Update(float deltaTimeSeconds)
    {
        ENGINE_PROFILE_SCOPE("DemoScene::Update");

        const auto now = std::chrono::steady_clock::now();

        const double elapsedSeconds = std::chrono::duration<double>(now - m_AnimStartTime).count();

        const float angle = Math::ToRadians(static_cast<float>(std::fmod(elapsedSeconds * 90.0, 360.0)));

        const Math::Mat4 centerToOrigin = Math::CreateTranslation(Math::Vec3{0.0f, -121.3844f, -2.9554f});

        const Math::Mat4 scale = Math::CreateScale(Math::Vec3{0.005f});

        const Math::Mat4 model = Math::CreateRotationY(angle) * scale * centerToOrigin;

        m_Scene.ForEach<Core::TransformComponent, const HorsePlacement>(
            [&](Core::SceneEntity, Core::TransformComponent& transform, const HorsePlacement& placement)
            {
                transform.Local = Math::CreateTranslation(Math::Vec3{placement.X, 0.0f, 0.0f}) * model;
            }
        );

        ExtractDrawCommands();
    }

    void DemoScene::CreateHorse(float x, const char* name, const Core::Material& material)
    {
        auto horse = m_Scene.CreateEntity();
        ENGINE_ASSERT(horse.IsAlive(), "Could not create horse.");

        auto* placement = horse.AddComponent<HorsePlacement>(HorsePlacement{x, name});
        auto* transform = horse.AddComponent<Core::TransformComponent>();
        auto* renderer = horse.AddComponent<Core::MeshRendererComponent>(
            Core::MeshRendererComponent{m_Mesh.get(), &material}
        );
        auto* nameComponent = horse.AddComponent<Core::NameComponent>(Core::NameComponent{name});

        ENGINE_ASSERT(placement && transform && renderer && nameComponent,
            "Could not initialize horse components");
    }

    void DemoScene::ExtractDrawCommands()
    {
        m_DrawCommands.clear();
        m_Scene.ForEach<const Core::TransformComponent, const Core::MeshRendererComponent>(
            [&](Core::SceneEntity, const Core::TransformComponent& transform, const Core::MeshRendererComponent& renderer)
            {
                if (renderer.Geometry && renderer.Surface)
                    m_DrawCommands.push_back({renderer.Geometry, renderer.Surface, transform.Local});
            }
        );
    }
}
