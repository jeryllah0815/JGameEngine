#include "pch.h"
#include "Application.h"
#include "SDL3/SDL.h"

#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"

#include "Input.h"

#include "Graphics/Renderer.h"
#include "Graphics/PrimitiveMeshes.h"

namespace Core {
    
    Application* Application::s_Instance = nullptr;

    Application::Application(const std::string& name, CommandLineArgs args)
        : m_CommandLineArgs(args)
        , m_name(name)
    {
        Logger::Init();
        if (s_Instance) 
        {
            ENGINE_LOG_ERROR("Application already exists!");
            exit(1);
        }
        s_Instance = this;
    }

    Application::~Application() 
    {
        s_Instance = nullptr;
    }

    void Application::Init() 
    {
        Renderer::SetAPI(RendererAPI::Vulkan);

        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            ENGINE_CORE_ASSERT(false, std::format("Failed to initialize SDL: {0}", SDL_GetError()).c_str());
        }

        m_EventDispatcher = CreateUnique<EventDispatcher>();
        m_Window = CreateUnique<Window>(WindowProps(m_name.c_str(), 1280, 720), m_EventDispatcher.get());

        m_GraphicsContext = GraphicsContext::Create();
        if (m_GraphicsContext)
            m_GraphicsContext->Init(m_Window.get());

        m_EventDispatcher->Subscribe(EventType::WindowClose, [this](Event& e) { OnWindowClose(e); });

        const MeshData cube = PrimitiveMeshes::CreateCube();
        m_TestMesh = m_GraphicsContext->CreateMesh(cube);
    }

    void Application::Run()
     {
        ENGINE_LOG_INFO("Application is running!");

        //Temporary event loop
        isRunning = true;
        while (isRunning) 
        {
            SDL_Window* window = m_Window->GetSDLWindow();

            if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
            {
                SDL_Event event{};

                if (SDL_WaitEventTimeout(&event, 100))
                    HandleEvent(event);
            }

            HandleEvent();
            
            if (!isRunning)
                break;
            
            if (SDL_GetWindowFlags(window) & SDL_WINDOW_MINIMIZED)
                continue;

            DrawFrame();
        }
        
        m_GraphicsContext->WaitIdle();
        m_TestMesh.reset();
        m_GraphicsContext.reset();

        m_Window.reset();
        SDL_Quit();
    }

    void Application::HandleEvent() 
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
            HandleEvent(event);
    }

    void Application::HandleEvent(const SDL_Event& event)
    {
        switch (event.type)
        {
            case SDL_EVENT_QUIT:
            {
                Application::DispatchEvent<Core::Event>(EventType::WindowClose);
                break;
            }
            case SDL_EVENT_KEY_DOWN:
            {
                Input::UpdateKeyState(event.key.scancode, true);
                Application::DispatchEvent<KeyPressedEvent>(event.key.scancode, event.key.repeat);
                break;
            }
            case SDL_EVENT_KEY_UP:
            {
                Input::UpdateKeyState(event.key.scancode, false);
                Application::DispatchEvent<KeyReleasedEvent>(event.key.scancode);
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
            {
                Input::UpdateMouseButtonState(event.button.button, true);
                Application::DispatchEvent<MouseButtonPressedEvent>(event.button.button);
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP:
            {
                Input::UpdateMouseButtonState(event.button.button, false);
                Application::DispatchEvent<MouseButtonReleasedEvent>(event.button.button); 
                break;
            }
            case SDL_EVENT_MOUSE_MOTION:
            {
                Input::UpdateMousePosition(event.motion.x, event.motion.y);    
                break;
            } 
            case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            {
                if (m_GraphicsContext)
                    m_GraphicsContext->RequestResize();
                break;
            }
            case SDL_EVENT_WINDOW_FOCUS_LOST:
            {
                Input::ResetPressedState();
                Application::DispatchEvent<Core::Event>(EventType::WindowLostFocus);
                break;
            }
        }
    }

    void Application::DrawFrame()
    {
        m_GraphicsContext->RenderFrame(*m_TestMesh);
    }

    void Application::OnWindowClose(Event& event) 
    {
        isRunning = false;
    }

    template <typename T, typename... Args>
    T Application::DispatchEvent(Args&&... args)
    {
        T event(std::forward<Args>(args)...);
        s_Instance->m_EventDispatcher->Dispatch(event);
        return event;
    }
}