#include "pch.h"
#include "Application.h"
#include "Debug/Logger.h"
#include "SDL3/SDL.h"

#include "Events/KeyEvents.h"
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
        m_eventDispatcher->Subscribe(EventType::KeyPressed, [this](Event& e) { OnKeyPressed(e); });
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
                    Event e{ EventType::WindowClose };
                    m_eventDispatcher->Dispatch(e);
                    break;
                }
                case SDL_EVENT_KEY_DOWN:
                {
                    Input::UpdateKeyState(event.key.scancode, true);

                    KeyPressedEvent e{event.key.scancode, event.key.repeat};
                    m_eventDispatcher->Dispatch(e);
                    break;
                }
                case SDL_EVENT_KEY_UP:
                {
                    Input::UpdateKeyState(static_cast<Key::KeyCode>(event.key.scancode), false);

                    KeyReleasedEvent e{event.key.scancode};
                    m_eventDispatcher->Dispatch(e);
                    break;
                }
            }
        }    
    }

    void Application::OnWindowClose(Event& event) 
    {
        isRunning = false;
    }

    void Application::OnKeyPressed(Event& event) 
    {
        auto& keyEvent = static_cast<KeyPressedEvent&>(event);
        //ENGINE_LOG_INFO("Key Pressed: {0} (repeat: {1})", keyEvent.keycode, keyEvent.repeatCount);
    }
}