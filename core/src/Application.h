#pragma once
#include "Window.h"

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

    class Application 
    {
    public:
        Application(const std::string& name = "Core Engine", CommandLineArgs args = CommandLineArgs());
        virtual ~Application();

        void Init();
        void Run();
    private:
        static Application* s_instance;

        bool isRunning = false;
        std::string m_name;
        CommandLineArgs m_CommandLineArgs;
        Window* m_window;
    };
}