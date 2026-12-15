#pragma once
#include "Core/base.h"
#include "Window.h"
#include "Events/EventDispatcher.h"
#include "Graphics/GraphicsContext.h"
#include "Graphics/Mesh.h"
#include "Graphics/Texture2D.h"
#include "Graphics/Material.h"
#include "Graphics/PerspectiveCamera.h"
#include "Graphics/FreeCameraController.h"
#include "Graphics/DrawCommand.h"

#include <string>
#include <chrono>
#include <array>

union SDL_Event;

namespace Core {
    struct CommandLineArgs
    {
        int count = 0;
        char** Args = nullptr;

        const char* operator[](int index) const
        {
            return Args[index];
        }
    };

    class CORE_API Application 
    {
    public:
        Application(const std::string& name = "Core Engine", CommandLineArgs args = CommandLineArgs());
        virtual ~Application();

        void Init();
        void Run();

    private:
        void HandleEvent();
        void HandleEvent(const SDL_Event& event);
        void Update(float deltaTimeSeconds);
        void DrawFrame();
        void OnWindowClose(Event& event);
        
        template <typename T, typename... Args>
        static T DispatchEvent(Args&&... args);
    private:
        static Application* s_Instance;

        bool isRunning = false;
        std::string m_name;
        CommandLineArgs m_CommandLineArgs;
        Unique<Window> m_Window;
        Unique<EventDispatcher> m_EventDispatcher;
        Unique<GraphicsContext> m_GraphicsContext;

        PerspectiveCamera m_Camera;
        Unique<FreeCameraController> m_CameraController;
        float m_DeltaTimeSeconds = 0.0f;

        std::array<DrawCommand, 2> m_DrawCommands{};
        
        Unique<Mesh> m_TestMesh;
        Unique<Texture2D> m_TestTexture;
        Unique<Texture2D> m_TestNormalTexture;
        Unique<Texture2D> m_FlatNormalTexture;
        Unique<Material> m_TestMaterial;
        Unique<Mesh> m_TestMesh2;
        Unique<Texture2D> m_TestTexture2;
        Unique<Material> m_TestMaterial2;
        std::chrono::steady_clock::time_point m_AnimStartTime{};
    };
}