#include "pch.h"
#include "Application.h"
#include "SDL3/SDL.h"

#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"

#include "Input.h"

#include "Graphics/Renderer.h"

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
    }

    void Application::Run()
     {
        ENGINE_LOG_INFO("Application is running!");

        //Temporary event loop
        isRunning = true;
        while (isRunning) 
        {
            HandleEvent();
        
            // Test: Detect if 'W' is currently held down
            // if (Input::IsKeyPressed(Key::W)) 
            // {
            //     ENGINE_LOG_TRACE("Polling: 'W' is being held!");
            // }
            // // Test: Detect a key combination (e.g., Ctrl + S)
            // if (Input::IsKeyPressed(Key::LeftControl) && Input::IsKeyPressed(Key::S))
            // {
            //     ENGINE_LOG_INFO("Polling: Saving progress (Ctrl+S detected)");
            // }
            // Test: Detect mouse button state
            // if(Input::IsMouseButtonPressed(Mouse::Left))
            // {
            //     auto [x, y] = Input::GetMousePosition();
            //     ENGINE_LOG_TRACE("Polling: Left mouse button is held at position ({0}, {1})", x, y);
            // }
            // if(Input::IsMouseButtonPressed(Mouse::Right))
            // {
            //     auto [x, y] = Input::GetMousePosition();
            //     ENGINE_LOG_TRACE("Polling: Right mouse button is held at position ({0}, {1})", x, y);
            // }
        }
        
        SDL_Quit();
    }

    void Application::HandleEvent() 
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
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
            }
        }    
    }

    void Application::DrawFrame()
    {
        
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