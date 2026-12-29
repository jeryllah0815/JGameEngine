#pragma once

#include <chrono>
#include <span>
#include <vector>

#include "Core/base.h"
#include "Graphics/DrawCommand.h"
#include "Graphics/Material.h"
#include "Graphics/Mesh.h"
#include "Graphics/Texture2D.h"
#include "Scene/Scene.h"

namespace Core
{
    class GraphicsContext;
}

namespace Editor
{
    class DemoScene
    {
    public:
        explicit DemoScene(Core::GraphicsContext& context);
        ~DemoScene();

        void Update(float deltaTimeSeconds);

        std::span<const Core::DrawCommand> GetDrawCommands() const { return m_DrawCommands; }
        [[nodiscard]]
        Core::Scene& GetScene() { return m_Scene; }

        DemoScene(const DemoScene&) = delete;
        DemoScene& operator=(const DemoScene&) = delete;
        DemoScene(DemoScene&&) = delete;
        DemoScene& operator=(DemoScene&&) = delete;
    private:
        void CreateHorse(float x, const char* name, const Core::Material& material);
        void ExtractDrawCommands();
    private:
        Core::Unique<Core::Mesh> m_Mesh;

        Core::Unique<Core::Texture2D> m_ColorTexture;
        Core::Unique<Core::Texture2D> m_NormalTexture;

        Core::Unique<Core::Material> m_Material;
        Core::Unique<Core::Material> m_ComparisonMaterial;

        Core::Scene m_Scene;
        std::vector<Core::DrawCommand> m_DrawCommands{};

        std::chrono::steady_clock::time_point m_AnimStartTime{};
    };
}
