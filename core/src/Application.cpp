#include "Application.h"

namespace Core {
    Application* Application::s_instance = nullptr;

    Application::Application(const std::string& name, CommandLineArgs args)
        : m_CommandLineArgs(args) 
        {
        if (s_instance) {
            std::cerr << "Application already exists!" << std::endl;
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
        m_window = Window::Create("Game Engine", 800, 600);
    }

    void Application::Run()
     {
        std::cout << "Application is running! Testing Window" << std::endl;

        //Temporary event loop
        isRunning = true;
        while (isRunning) 
        {
            SDL_Event event;

            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    isRunning = false;
                }
            }
        }      
    }
}