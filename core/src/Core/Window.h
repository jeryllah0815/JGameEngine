#pragma once
#include "Core/base.h"
#include "Events/EventDispatcher.h"

class SDL_Window;

namespace Core 
{
    struct WindowProps
    {
        const char* title;
        int width;
        int height;

        WindowProps(const char* title = "Core Engine", int width = 800, int height = 600)
            : title(title), width(width), height(height) {}
    };

    class CORE_API Window
    {
    public:
        Window(const WindowProps& props = WindowProps(), EventDispatcher* eventDispatcher = nullptr);
        ~Window();

        SDL_Window* GetSDLWindow() const { return m_Window; }

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        Window(Window&&) = delete;
        Window& operator=(Window&&) = delete;


        void SetRelativeMouseMode(bool enabled);
        bool IsRelativeMouseModeEnabled() const;
        bool HasInputFocus() const;
    private:
        SDL_Window* m_Window = nullptr;
        EventDispatcher* m_EventDispatcher = nullptr;
    };
} // namespace Core