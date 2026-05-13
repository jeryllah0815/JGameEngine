#pragma once
#include "base.h"
#include "Window.h"
#include "Events/EventDispatcher.h"

#include <string>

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
        void OnWindowClose(Event& event);
        
        template <typename T, typename... Args>
        static T DispatchEvent(Args&&... args);
    private:
        static Application* s_instance;

        bool isRunning = false;
        std::string m_name;
        CommandLineArgs m_CommandLineArgs;
        Unique<Window> m_window;
        Unique<EventDispatcher> m_eventDispatcher;
    };
}