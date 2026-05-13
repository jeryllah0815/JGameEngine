#include "pch.h"
#include "Application.h"
#include "Debug/Logger.h"
#include "SDL3/SDL.h"

#include "Events/KeyEvents.h"
#include "Events/MouseEvents.h"

#include "Input.h"
namespace Core {
    
    Application* Application::s_instance = nullptr;

    Application::Application(const std::string& name, CommandLineArgs args)
        : m_CommandLineArgs(args)
        , m_name(name)
    {
        Logger::Init();
        if (s_instance) 
        {
            ENGINE_LOG_ERROR("Application already exists!");
            exit(1);
        }
        s_instance = this;
    }

    Application::~Application() 
    {
        s_instance = nullptr;
    }

    void Application::Init() 
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            ENGINE_LOG_ERROR("Failed to initialize SDL: {0}", SDL_GetError());
            exit(-1);
        }

        m_eventDispatcher = CreateUnique<EventDispatcher>();
        m_window = CreateUnique<Window>(WindowProps(m_name.c_str(), 1280, 720), m_eventDispatcher.get());

        m_eventDispatcher->Subscribe(EventType::WindowClose, [this](Event& e) { OnWindowClose(e); });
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

    void Application::OnWindowClose(Event& event) 
    {
        isRunning = false;
    }

    template <typename T, typename... Args>
    T Application::DispatchEvent(Args&&... args)
    {
        T event(std::forward<Args>(args)...);
        s_instance->m_eventDispatcher->Dispatch(event);
        return event;
    }
}