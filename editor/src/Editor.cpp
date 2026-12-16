#include "core.h"
#include "DemoScene.h"

#include <imgui.h>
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
        }
        void OnUpdate(float deltaTimeSeconds) override
        {
            m_Scene->Update(deltaTimeSeconds);
        }

        void OnImGuiRender() override
        {
            ImGui::ShowDemoWindow();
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
        Core::Unique<DemoScene> m_Scene;
    };
}

int main(int argc, char** argv) 
{
    Editor::EditorApplication app({argc, argv});

    app.Init();
    app.Run();
    
    return 0;
}