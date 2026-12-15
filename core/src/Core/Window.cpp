#include "pch.h"
#include "Window.h"
#include "SDL3/SDL.h"
#include "Graphics/Renderer.h"
namespace Core {
    Window::Window(const WindowProps& props, EventDispatcher* eventDispatcher) 
        : m_EventDispatcher(eventDispatcher) {

        SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;

        switch(Renderer::GetAPI())
        {
            case RendererAPI::Vulkan:
                flags |= SDL_WINDOW_VULKAN;
                break;
            default:
                ENGINE_LOG_ERROR("Unsupported Renderer API!");
                exit(1);
        }

        m_Window = SDL_CreateWindow(
            props.title,
            props.width,
            props.height,
            flags
        );

        if (!m_Window) 
        {
            ENGINE_LOG_ERROR("Failed to create window: {0}", SDL_GetError());
            exit(1);
        }
    }

    Window::~Window() 
    {
        ENGINE_LOG_INFO("Destroying window...");
        SDL_DestroyWindow(m_Window);
    }

    void Window::SetRelativeMouseMode(bool enabled)
    {
        if (IsRelativeMouseModeEnabled() == enabled)
            return;

        const bool success = SDL_SetWindowRelativeMouseMode(m_Window, enabled);

        ENGINE_CORE_ASSERT(
            success,
            std::format(
                "Failed to change relative mouse mode: {}",
                SDL_GetError()));
    }

    bool Window::IsRelativeMouseModeEnabled() const
    {
        return SDL_GetWindowRelativeMouseMode(m_Window);
    }

    bool Window::HasInputFocus() const
    {
        return (SDL_GetWindowFlags(m_Window) &
                SDL_WINDOW_INPUT_FOCUS) != 0;
    }
} 