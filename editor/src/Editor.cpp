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

#include "ECS/Entity.h"
#include "ECS/Registry.h"
#include "ECS/Components/Position.h"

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

            m_Panels.push_back(Core::CreateUnique<HierarchyPanel>());
            m_Panels.push_back(Core::CreateUnique<InspectorPanel>());

            auto viewport = Core::CreateUnique<ViewportPanel>(GetGraphicsContext());

            m_ViewportPanel = viewport.get();

            m_Panels.push_back(std::move(viewport));
            m_Panels.push_back(Core::CreateUnique<ConsolePanel>());
            m_Panels.push_back(Core::CreateUnique<ProfilerPanel>());

            TestECS();
        }
        void OnUpdate(float deltaTimeSeconds) override { m_Scene->Update(deltaTimeSeconds); }

        void OnImGuiRender() override
        {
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

            ImPlot::DestroyContext();
        }

        std::span<const Core::DrawCommand> GetDrawCommands() const override { return m_Scene->GetDrawCommands(); }

    private:
        void TestECS()
        {
            using namespace Core::ECS;
            struct Health
            {
                explicit Health(int hp) : HP(hp) { LOG_INFO("Constructed Health with {}", HP);}
                int HP;
            };

            Registry registry;
            const Registry& view = registry;

            Entity horse = registry.CreateEntity();
            Entity tree = registry.CreateEntity();

            auto* position = registry.AddComponent<Position>(horse);
            if (!position)
                return;

            position->X = 10.0f;

            if (auto* editable = registry.GetComponent<Position>(horse))
                editable->X += 5.0f;

            if (const auto* readOnly = view.GetComponent<Position>(horse))
                LOG_INFO("Horse X: {}", readOnly->X);

            LOG_INFO("Tree has position: {}", view.HasComponent<Position>(tree));
            LOG_INFO("Missing HP: {}", view.GetComponent<Health>(horse) == nullptr);

            const bool first = registry.RemoveComponent<Position>(horse);
            const bool second = registry.RemoveComponent<Position>(horse);

            LOG_INFO("Removed : {}, again: {}", first, second);

            LOG_INFO("Gone: {}", view.GetComponent<Position>(horse) == nullptr);
        }
    private:
        Core::Unique<DemoScene> m_Scene;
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
