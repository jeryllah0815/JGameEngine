#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "core.h"
#include "DemoScene.h"

#include <utility>
#include <vector>
#include <imgui.h>
#include <implot.h>

#include "Panels/ConsolePanel.h"
#include "Panels/HierarchyPanel.h"
#include "Panels/InspectorPanel.h"
#include "Panels/ViewportPanel.h"
#include "Panels/ProfilerPanel.h"
#include "Scene/SceneEdit.h"

#include "SceneSelection.h"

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
            ImPlot::CreateContext();

            m_Scene = Core::CreateUnique<DemoScene>(GetGraphicsContext());

            GetCamera().SetView(
                Core::Math::Vec3{1.5f, 1.0f, 3.5f}, Core::Math::Vec3{0.0f}, Core::Math::Vec3{0.0f, 1.0f, 0.0f});

            SetCameraInputEnabled(false);

            m_Panels.push_back(Core::CreateUnique<HierarchyPanel>(m_Scene->GetScene(), m_Selection));
            m_Panels.push_back(Core::CreateUnique<InspectorPanel>(m_Scene->GetScene(), m_Selection));

            auto viewport = Core::CreateUnique<ViewportPanel>(GetGraphicsContext());

            m_ViewportPanel = viewport.get();

            m_Panels.push_back(std::move(viewport));
            m_Panels.push_back(Core::CreateUnique<ConsolePanel>());
            m_Panels.push_back(Core::CreateUnique<ProfilerPanel>());
        }
        void OnUpdate(float deltaTimeSeconds) override { m_Scene->Update(deltaTimeSeconds); }

        void OnImGuiRender() override
        {
            auto edits = m_Scene->GetScene().BeginEdit();

            if (ImGui::BeginMainMenuBar())
            {
                if (ImGui::BeginMenu("Window"))
                {
                    for (const auto& panel : m_Panels)
                    {
                        if (ImGui::MenuItem(panel->GetName().c_str(), nullptr, panel->IsOpen()))
                        {
                            panel->SetOpen(!panel->IsOpen());
                        }
                    }
                    ImGui::EndMenu();
                }
                ImGui::EndMainMenuBar();
            }

            ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

            m_ViewportPanel->SetMouseLookActive(IsCameraMouseLookActive());

            for (const auto& panel : m_Panels)
                panel->Draw(edits);

            edits.Playback();

            SetCameraInputWindow(m_ViewportPanel->GetInputWindow());
            SetCameraInputEnabled(m_ViewportPanel->IsCameraInputEnabled());
            if (m_ViewportPanel->ShouldStartMouseLook())
                StartCameraMouseLook();
        }

        void OnShutdown() override
        {
            m_Panels.clear();
            m_ViewportPanel = nullptr;

            m_Selection.Clear();
            m_Scene.reset();

            ImPlot::DestroyContext();
        }

        std::span<const Core::DrawCommand> GetDrawCommands() const override { return m_Scene->GetDrawCommands(); }

    private:
        Core::Unique<DemoScene> m_Scene;
        SceneSelection m_Selection;
        std::vector<Core::Unique<EditorPanel>> m_Panels;

        ViewportPanel* m_ViewportPanel = nullptr;
    };
}

SDL_AppResult SDLCALL SDL_AppInit(
    void** appstate,
    int argc,
    char** argv)
{
    auto app = Core::CreateUnique<Editor::EditorApplication>(
        Core::CommandLineArgs{argc, argv});

    app->Init();

    *appstate = app.release();

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDLCALL SDL_AppEvent(
    void* appstate,
    SDL_Event* event)
{
    if (!SDL_IsMainThread())
        return SDL_APP_CONTINUE;

    auto& app = *static_cast<Editor::EditorApplication*>(appstate);

    app.HandleEvent(*event);

    return app.IsRunning() ? SDL_APP_CONTINUE : SDL_APP_SUCCESS;
}

SDL_AppResult SDLCALL SDL_AppIterate(void* appstate)
{
    auto& app = *static_cast<Editor::EditorApplication*>(appstate);
    app.Tick();
    return app.IsRunning() ? SDL_APP_CONTINUE : SDL_APP_SUCCESS;
}

void SDLCALL SDL_AppQuit(
    void* appstate,
    SDL_AppResult)
{
    Core::Unique<Editor::EditorApplication> app{
        static_cast<Editor::EditorApplication*>(appstate)
    };

    if (app)
        app->Shutdown();
}
