#include "pch.h"
#include "Window.h"

#include <cstdlib>
#include <SDL3/SDL.h>

#include "Graphics/Renderer.h"
namespace Core 
{
    Window::Window(const WindowProps& props)
    {
        SDL_WindowFlags flags = SDL_WINDOW_RESIZABLE;

        switch(Renderer::GetAPI())
        {
            case RendererAPI::Vulkan:
                flags |= SDL_WINDOW_VULKAN;
                break;
            default:
                ENGINE_LOG_ERROR("Unsupported Renderer API!");
                std::exit(EXIT_FAILURE);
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
            std::exit(EXIT_FAILURE);
        }
    }

    Window::~Window() 
    {
        ENGINE_LOG_INFO("Destroying window...");
        SDL_DestroyWindow(m_Window);
    }

    void Window::SetRelativeMouseMode(bool enabled)
    {
        GetHandle().SetRelativeMouseMode(enabled);
    }

    WindowHandle Window::GetHandle() const
    {
        return WindowHandle(SDL_GetWindowID(m_Window));
    }

    bool Window::IsRelativeMouseModeEnabled() const
    {
        return GetHandle().IsRelativeMouseModeEnabled();
    }

    bool Window::HasInputFocus() const
    {
        return GetHandle().HasInputFocus();
    }
} 