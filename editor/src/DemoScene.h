#pragma once

#include <array>
#include <chrono>
#include <span>

#include "Core/base.h"
#include "Graphics/DrawCommand.h"
#include "Graphics/Material.h"
#include "Graphics/Mesh.h"
#include "Graphics/Texture2D.h"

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

        DemoScene(const DemoScene&) = delete;
        DemoScene& operator=(const DemoScene&) = delete;
        DemoScene(DemoScene&&) = delete;
        DemoScene& operator=(DemoScene&&) = delete;

    private:
        Core::Unique<Core::Mesh> m_Mesh;

        Core::Unique<Core::Texture2D> m_ColorTexture;
        Core::Unique<Core::Texture2D> m_NormalTexture;

        Core::Unique<Core::Material> m_Material;
        Core::Unique<Core::Material> m_ComparisonMaterial;

        std::array<Core::DrawCommand, 2> m_DrawCommands{};

        std::chrono::steady_clock::time_point m_AnimStartTime{};
    };
}
