#include "pch.h"
#include "Application.h"
#include "Debug/Logger.h"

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
        m_window = Window::Create(m_name.c_str(), 800, 600);
    }

    void Application::Run()
     {
        ENGINE_LOG_INFO("Application is running!");

        //Temporary event loop
        isRunning = true;
        while (isRunning) 
        {
            SDL_Event event;

            while (SDL_PollEvent(&event))
            {
                if (event.type == SDL_EVENT_QUIT) 
                {
                    isRunning = false;
                }
            }
        }      
    }
}