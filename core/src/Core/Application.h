#pragma once

#include <chrono>
#include <string>
#include <span>

#include "Core/base.h"
#include "Window.h"
#include "Events/EventDispatcher.h"
#include "Graphics/GraphicsContext.h"
#include "Graphics/PerspectiveCamera.h"
#include "Graphics/FreeCameraController.h"
#include "Graphics/DrawCommand.h"

union SDL_Event;

namespace Core
{
    class ImGuiLayer;

    struct CommandLineArgs
    {
        int count = 0;
        char** Args = nullptr;

        const char* operator[](int index) const { return Args[index]; }
    };

    class CORE_API Application
    {
    public:
        Application(const std::string& name = "Core Engine", CommandLineArgs args = CommandLineArgs());
        virtual ~Application();

        void Init();
        void HandleEvent(const SDL_Event& event);
        void Tick();
        void Shutdown();

        bool IsRunning() const { return m_IsRunning; }
    protected:
        virtual void OnInit() {}
        virtual void OnUpdate(float deltaTimeSeconds) {}
        virtual void OnImGuiRender() {}
        virtual void OnShutdown() {}
        virtual std::span<const DrawCommand> GetDrawCommands() const { return {}; }

        GraphicsContext& GetGraphicsContext()
        {
            ENGINE_CORE_ASSERT(m_GraphicsContext != nullptr, "Graphics context is not initialized!");
            return *m_GraphicsContext;
        }

        PerspectiveCamera& GetCamera() { return m_Camera; }
        void SetCameraInputEnabled(bool enabled) { m_CameraController->SetInputEnabled(enabled); }
        void SetCameraInputWindow(WindowHandle window) { m_CameraController->SetInputWindow(window); }
        void StartCameraMouseLook() { m_CameraController->StartMouseLook(); }
        bool IsCameraMouseLookActive() const { return m_CameraController->IsMouseLookActive(); }

    private:
        void BeginFrameIfNeeded();

        void Update(float deltaTimeSeconds);
        void BuildUI();
        void DrawFrame();
        void OnWindowClose(Event& event);

        template <typename T, typename... Args>
        void DispatchEvent(Args&&... args);
    private:
        inline static bool s_HasInstance = false;

        std::string m_Name;
        CommandLineArgs m_CommandLineArgs;

        Unique<Window> m_Window;
        Unique<EventDispatcher> m_EventDispatcher;
        Unique<GraphicsContext> m_GraphicsContext;
        Unique<ImGuiLayer> m_ImGuiLayer;

        PerspectiveCamera m_Camera;
        Unique<FreeCameraController> m_CameraController;

        std::chrono::steady_clock::time_point m_PreviousFrameTime{};

        bool m_IsRunning = false;
        bool m_FrameStarted = false;
        bool m_WaitingForEvents = false;
    };
}
