#include "Application.h"

namespace Core {
    Application* Application::s_instance = nullptr;

    Application::Application(const std::string& name, CommandLineArgs args)
        : m_CommandLineArgs(args) {
        if (s_instance) {
            std::cerr << "Application already exists!" << std::endl;
            exit(1);
        }
        s_instance = this;
    }

    Application::~Application() {
        s_instance = nullptr;
    }

    void Application::run() {
        std::cout << "Application is running!" << std::endl;
    }
}