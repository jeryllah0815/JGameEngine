#include "pch.h"
#include "Window.h"

namespace Core {
    Window::Window(const char* title, int width, int height) {
        m_window = SDL_CreateWindow(
            title, 
            width, 
            height, 
            SDL_WINDOW_OPENGL);

        if (!m_window) 
        {
            std::cerr << "Failed to create window: " << SDL_GetError() << std::endl;
            exit(1);
        }
    }

    Window::~Window() 
    {
        std::cout << "Destroying window..." << std::endl;
        SDL_DestroyWindow(m_window);
        SDL_Quit();
    }

    Window* Window::Create(const char* title, int width, int height) {
        return new Window(title, width, height);
    }

} // namespace Core