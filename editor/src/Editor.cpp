#include "core.h"
#include "DemoScene.h"

#include <utility>
#include <vector>
#include <imgui.h>

#include "Panels/ConsolePanel.h"
#include "Panels/HierarchyPanel.h"
#include "Panels/InspectorPanel.h"
#include "Panels/ViewportPanel.h"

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

            m_Panels.push_back(Core::CreateUnique<HierarchyPanel>());
            m_Panels.push_back(Core::CreateUnique<InspectorPanel>());

            auto viewport = Core::CreateUnique<ViewportPanel>(GetGraphicsContext());

            m_ViewportPanel = viewport.get();

            m_Panels.push_back(std::move(viewport));
            m_Panels.push_back(Core::CreateUnique<ConsolePanel>());
        }
        void OnUpdate(float deltaTimeSeconds) override
        {
            m_Scene->Update(deltaTimeSeconds);
        }

        void OnImGuiRender() override
        {
            if (ImGui::BeginMainMenuBar())
            {
                if (ImGui::BeginMenu("Window"))
                {
                    for(const auto& panel : m_Panels)
                    {
                        if (ImGui::MenuItem(
                            panel->GetName().c_str(),
                            nullptr,
                            panel->IsOpen()))
                        {
                            panel->SetOpen(!panel->IsOpen());
                        }
                    }
                    ImGui::EndMenu();
                }
                ImGui::EndMainMenuBar();
            }

            ImGui::DockSpaceOverViewport(
                0,
                ImGui::GetMainViewport());

            m_ViewportPanel->SetMouseLookActive(IsCameraMouseLookActive());

            for (const auto& panel : m_Panels)
                panel->Draw();

            SetCameraInputWindow(m_ViewportPanel->GetInputWindow());
            SetCameraInputEnabled(m_ViewportPanel->IsCameraInputEnabled());
            if (m_ViewportPanel->ShouldStartMouseLook())
                StartCameraMouseLook();
        }
        
        void OnShutdown() override
        {
            m_Panels.clear();
            m_ViewportPanel = nullptr;
            
            m_Scene.reset();
        }

        std::span<const Core::DrawCommand> GetDrawCommands() const override
        {
            return m_Scene->GetDrawCommands();
        }
    private:   
        Core::Unique<DemoScene> m_Scene;
        std::vector<Core::Unique<EditorPanel>> m_Panels;

        ViewportPanel* m_ViewportPanel = nullptr;
    };
}

int main(int argc, char** argv) 
{
    Editor::EditorApplication app({argc, argv});

    app.Init();
    app.Run();
    
    return 0;
}