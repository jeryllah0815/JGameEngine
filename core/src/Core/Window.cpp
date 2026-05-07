#include "pch.h"
#include "Window.h"
#include "SDL3/SDL.h"

namespace Core {
    Window::Window(const WindowProps& props, EventDispatcher* eventDispatcher) 
        : m_eventDispatcher(eventDispatcher) {
        m_window = SDL_CreateWindow(
            props.title,
            props.width,
            props.height,
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
        );

        if (!m_window) 
        {
            ENGINE_LOG_ERROR("Failed to create window: {0}", SDL_GetError());
            exit(1);
        }
    }

    Window::~Window() 
    {
        ENGINE_LOG_INFO("Destroying window...");
        SDL_DestroyWindow(m_window);
    }
} // namespace Core