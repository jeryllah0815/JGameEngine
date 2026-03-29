#pragma once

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

    class Application {
    public:
        Application(const std::string& name = "Core Engine", CommandLineArgs args = CommandLineArgs());
        virtual ~Application();

        void run();
    private:
        static Application* s_instance;
        CommandLineArgs m_CommandLineArgs;

    };
}