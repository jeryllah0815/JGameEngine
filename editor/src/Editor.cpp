#include "core.h"
#include "DemoScene.h"

#include <algorithm>
#include <imgui.h>

#include "Core/UI/UIRenderer.h"
#include "Panels/ConsolePanel.h"

namespace Editor
{
    class EditorApplication final : public Core::Application
    {
    public:
        explicit EditorApplication(Core::CommandLineArgs args)
            : Core::Application("JGame Editor", args)
        {
        }
    protected:
        void OnInit() override
        {
            m_Scene = Core::CreateUnique<DemoScene>(GetGraphicsContext());
            
            GetCamera().SetView(
                Core::Math::Vec3{1.5f, 1.0f, 3.5f},
                Core::Math::Vec3{0.0f},
                Core::Math::Vec3{0.0f, 1.0f, 0.0f});

            SetCameraInputEnabled(false);
        }
        void OnUpdate(float deltaTimeSeconds) override
        {
            m_Scene->Update(deltaTimeSeconds);
        }

        void OnImGuiRender() override
        {
            ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());
            DrawHierarchyPanel();
            DrawInspectorPanel();
            DrawViewportPanel();
            m_ConsolePanel.Draw();
        }
        
        void OnShutdown() override
        {
            m_Scene.reset();
        }

        std::span<const Core::DrawCommand> GetDrawCommands() const override
        {
            return m_Scene->GetDrawCommands();
        }
    private:
        void DrawViewportPanel()
        {
            bool cameraInputEnabled = false;
            bool startMouseLook = false;

            ImGui::SetNextWindowSize(
                ImVec2{800.0f, 500.0f},
                ImGuiCond_FirstUseEver);

            if (ImGui::Begin("Viewport"))
            {
                auto& graphics = GetGraphicsContext();
                const auto& texture = graphics.GetSceneColorTexture();

                const ImVec2 available = ImGui::GetContentRegionAvail();

                if (available.x > 0.0f && available.y > 0.0f)
                {
                    const ImVec2 framebufferScale = ImGui::GetWindowViewport()->FramebufferScale;

                    const uint32_t pixelWidth = std::max(
                        1u, 
                        static_cast<uint32_t>(available.x * framebufferScale.x));
                    
                    const uint32_t pixelHeight = std::max(
                        1u, 
                        static_cast<uint32_t>(available.y * framebufferScale.y));
                    
                    graphics.RequestSceneResize(pixelWidth, pixelHeight);

                    const float width = static_cast<float>(texture.GetWidth());
                    const float height = static_cast<float>(texture.GetHeight());

                    const float scale = std::min(
                        available.x / width,
                        available.y / height);

                    const ImTextureID textureID = graphics.GetUIRenderer().RegisterTexture(texture);

                    ImGui::Image(
                        textureID,
                        ImVec2{width * scale, height * scale});

                    const bool imageHovered = ImGui::IsItemHovered();
                    const bool inputBlocked = 
                        ImGui::GetIO().WantTextInput ||
                        ImGui::IsPopupOpen(
                            nullptr,
                            ImGuiPopupFlags_AnyPopup
                        );

                    cameraInputEnabled = 
                        !inputBlocked &&
                        (imageHovered || IsCameraMouseLookActive());

                    startMouseLook = cameraInputEnabled && imageHovered && ImGui::IsMouseClicked(ImGuiMouseButton_Right);

                    if (startMouseLook)
                        ImGui::SetWindowFocus();
                }
            }

            ImGui::End();

            SetCameraInputEnabled(cameraInputEnabled);

            if (startMouseLook)
                StartCameraMouseLook();
        }
        void DrawHierarchyPanel()
        {
            if (ImGui::Begin("Hierarchy"))
            {
                ImGui::TextUnformatted("Demo Scene");
            }

            ImGui::End();
        }
        void DrawInspectorPanel()
        {
            if (ImGui::Begin("Inspector"))
            {
                ImGui::TextDisabled("No selection");
            }

            ImGui::End();
        }    
    private:   
        Core::Unique<DemoScene> m_Scene;
        ConsolePanel m_ConsolePanel;
    };
}

int main(int argc, char** argv) 
{
    Editor::EditorApplication app({argc, argv});

    app.Init();
    app.Run();
    
    return 0;
}