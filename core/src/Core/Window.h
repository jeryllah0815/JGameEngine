#pragma once
#include "Core/base.h"
#include "Core/WindowHandle.h"

struct SDL_Window;

namespace Core
{
    struct WindowProps
    {
        const char* title;
        int width;
        int height;

        WindowProps(const char* title = "Core Engine", int width = 800, int height = 600)
            : title(title)
            , width(width)
            , height(height)
        {
        }
    };

    class CORE_API Window
    {
    public:
        Window(const WindowProps& props = WindowProps());
        ~Window();

        void SetRelativeMouseMode(bool enabled);

        SDL_Window* GetSDLWindow() const { return m_Window; }
        WindowHandle GetHandle() const;
        bool IsRelativeMouseModeEnabled() const;
        bool HasInputFocus() const;

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;

    private:
        SDL_Window* m_Window = nullptr;
    };
} // namespace Core
