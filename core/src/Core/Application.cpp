#include "pch.h"
#include "Application.h"

#include <algorithm>
#include <chrono>
#include <format>

#include <SDL3/SDL.h>

#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"

#include "Input.h"

#include "Math/MatrixFunctions.h"

#include "Graphics/Renderer.h"
#include "Graphics/RenderFrameData.h"
#include "Graphics/DrawCommand.h"

#include "UI/ImGuiLayer.h"
#include "UI/UIRenderer.h"

#include "Debug/Profiler.h"
#include "Debug/ProfileHistory.h"
#include "Debug/ProfileRecorder.h"

namespace Core
{
    Application::Application(const std::string& name, CommandLineArgs args)
        : m_Name(name)
        , m_CommandLineArgs(args)
    {
        Logger::Init();

        ENGINE_CORE_ASSERT(!s_HasInstance, "Application already exists!");
        s_HasInstance = true;
    }

    Application::~Application()
    {
        s_HasInstance = false;
    }

    void Application::Init()
    {
        Renderer::SetAPI(RendererAPI::Vulkan);

        const bool initialized = SDL_Init(SDL_INIT_VIDEO);

        ENGINE_CORE_ASSERT(initialized, std::format("Failed to initialize SDL: {0}", SDL_GetError()).c_str());

        m_EventDispatcher = CreateUnique<EventDispatcher>();
        m_Window = CreateUnique<Window>(WindowProps(m_Name.c_str(), 1280, 720));

        m_GraphicsContext = GraphicsContext::Create();
        ENGINE_CORE_ASSERT(m_GraphicsContext != nullptr, "Failed to create graphics context!");

        m_GraphicsContext->Init(m_Window.get());

        m_ImGuiLayer = CreateUnique<ImGuiLayer>(*m_Window);

        m_GraphicsContext->InitUI();

        m_EventDispatcher->Subscribe(EventType::WindowClose, [this](Event& e) { OnWindowClose(e); });

        m_CameraController = CreateUnique<FreeCameraController>(*m_Window, *m_EventDispatcher);

        OnInit();
    }

    void Application::Run()
    {
        ENGINE_LOG_INFO("Application is running!");

        m_IsRunning = true;
        auto previousFrameTime = std::chrono::steady_clock::now();

        while (m_IsRunning)
        {
            Input::BeginFrame();

            if (!m_ImGuiLayer->HasVisibleWindows())
            {
                SDL_Event event{};

                if (SDL_WaitEventTimeout(&event, 100))
                    HandleEvent(event);
            }
            ENGINE_PROFILE_BEGIN_FRAME();

            HandleEvent();

            const auto currentFrameTime = std::chrono::steady_clock::now();
            const float elapsedSeconds = std::chrono::duration<float>(currentFrameTime - previousFrameTime).count();
            previousFrameTime = currentFrameTime;
            m_DeltaTimeSeconds = std::clamp(elapsedSeconds, 0.0f, 0.1f);

            if (!m_IsRunning)
            {
                ENGINE_PROFILE_CANCEL_FRAME();
                break;
            }

            if (!m_ImGuiLayer->HasVisibleWindows())
            {
                ENGINE_PROFILE_CANCEL_FRAME();
                continue;
            }

            BuildUI();
            Update(m_DeltaTimeSeconds);
            DrawFrame();

            ENGINE_PROFILE_END_FRAME();

            {
                using namespace Core::Profiling;

                const auto count = ProfileHistory::GetFrameCount();

                if (count > 0)
                {
                    const auto* oldest = ProfileHistory::GetFrame(0);
                    const auto* newest = ProfileHistory::GetFrame(count - 1);

                    if (newest->FrameNumber % 100 == 0)
                    {
                        ENGINE_LOG_INFO(
                            "History | Count: {} | Oldest: {} | Newest: {}",
                            count,
                            oldest->FrameNumber,
                            newest->FrameNumber);

                        for (std::size_t i = 0; i < oldest->EventCount; ++i)
                        {
                            const auto* event = ProfileHistory::GetEvent(0, i);

                            ENGINE_LOG_INFO(
                                "[{}] {} | {:.3f} ms | Parent: {}",
                                i,
                                ProfileRecorder::GetScopeName(event->Scope),
                                event->DurationNs / 1'000'000.0,
                                event->ParentIndex);
                        }
                    }
                }
            }
        }

        m_GraphicsContext->WaitIdle();

        m_CameraController.reset();

        OnShutdown();

        m_GraphicsContext->ShutdownUI();
        m_ImGuiLayer.reset();

        m_GraphicsContext.reset();
        m_Window.reset();

        SDL_Quit();
    }

    void Application::HandleEvent()
    {
        ENGINE_PROFILE_FUNCTION();

        SDL_Event event;

        while (SDL_PollEvent(&event))
            HandleEvent(event);
    }

    void Application::HandleEvent(const SDL_Event& event)
    {
        if (m_ImGuiLayer)
            m_ImGuiLayer->ProcessEvent(event);

        const SDL_WindowID mainWindowID = SDL_GetWindowID(m_Window->GetSDLWindow());

        switch (event.type)
        {
        case SDL_EVENT_QUIT:
        {
            DispatchEvent<Core::Event>(EventType::WindowClose);
            break;
        }
        case SDL_EVENT_KEY_DOWN:
        {
            Input::UpdateKeyState(event.key.scancode, true);
            DispatchEvent<KeyPressedEvent>(event.key.scancode, event.key.repeat);
            break;
        }
        case SDL_EVENT_KEY_UP:
        {
            Input::UpdateKeyState(event.key.scancode, false);
            DispatchEvent<KeyReleasedEvent>(event.key.scancode);
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        {
            Input::UpdateMouseButtonState(event.button.button, true);
            DispatchEvent<MouseButtonPressedEvent>(event.button.button);
            break;
        }
        case SDL_EVENT_MOUSE_BUTTON_UP:
        {
            Input::UpdateMouseButtonState(event.button.button, false);
            DispatchEvent<MouseButtonReleasedEvent>(event.button.button);
            break;
        }
        case SDL_EVENT_MOUSE_MOTION:
        {
            Input::UpdateMousePosition(event.motion.x, event.motion.y);
            Input::AccumulateMouseDelta(event.motion.xrel, event.motion.yrel);
            break;
        }
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        {
            if (event.window.windowID == mainWindowID && m_GraphicsContext)
                m_GraphicsContext->RequestResize();
            break;
        }
        case SDL_EVENT_WINDOW_FOCUS_LOST:
        {
            Input::ResetPressedState();
            DispatchEvent<Core::Event>(EventType::WindowLostFocus);
            break;
        }
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
        {
            if (event.window.windowID == mainWindowID)
                DispatchEvent<Core::Event>(EventType::WindowClose);

            break;
        }
        }
    }

    void Application::Update(float deltaTimeSeconds)
    {
        ENGINE_PROFILE_FUNCTION();

        m_CameraController->Update(m_Camera, deltaTimeSeconds);

        OnUpdate(deltaTimeSeconds);
    }

    void Application::BuildUI()
    {
        ENGINE_PROFILE_FUNCTION();

        if (m_GraphicsContext->NeedsUIRebuild())
        {
            m_GraphicsContext->ShutdownUI();
            m_ImGuiLayer->RestartPlatformBackend(*m_Window);
            m_GraphicsContext->InitUI();
        }
        m_GraphicsContext->PrepareFrame();

        m_GraphicsContext->GetUIRenderer().NewFrame();
        m_ImGuiLayer->NewFrame();

        OnImGuiRender();

        m_ImGuiLayer->EndFrame();
    }

    void Application::DrawFrame()
    {
        ENGINE_PROFILE_FUNCTION();

        const auto& sceneTexture = m_GraphicsContext->GetSceneColorTexture();

        const float aspectRatio =
            static_cast<float>(sceneTexture.GetWidth()) / static_cast<float>(sceneTexture.GetHeight());

        m_Camera.SetPerspective(Math::ToRadians(45.0f), aspectRatio, 0.1f, 10.0f);

        RenderFrameData frameData{};

        frameData.View = m_Camera.GetView();
        frameData.Projection = m_Camera.GetProjection();
        frameData.CameraPosition = m_Camera.GetPosition();

        m_GraphicsContext->RenderFrame(GetDrawCommands(), frameData);
    }

    void Application::OnWindowClose(Event& event)
    {
        m_IsRunning = false;
    }

    template <typename T, typename... Args> void Application::DispatchEvent(Args&&... args)
    {
        T event(std::forward<Args>(args)...);
        m_EventDispatcher->Dispatch(event);
    }
}
