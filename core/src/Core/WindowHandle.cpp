#include "pch.h"
#include "WindowHandle.h"

#include <format>
#include <SDL3/SDL.h>

namespace Core
{
    void WindowHandle::SetRelativeMouseMode(bool enabled)
    {
        SDL_Window* window = ResolveWindow();

        if (!window)
            return;

        if (SDL_GetWindowRelativeMouseMode(window) == enabled)
            return;

        const bool success = SDL_SetWindowRelativeMouseMode(window, enabled);

        ENGINE_CORE_ASSERT(
            success,
            std::format(
                "Failed to change relative mouse mode: {}",
                SDL_GetError()));
    }

    bool WindowHandle::IsValid() const
    {
        return ResolveWindow() != nullptr;
    }

    bool WindowHandle::HasInputFocus() const
    {
        SDL_Window* window = ResolveWindow();
        return window != nullptr &&
            (SDL_GetWindowFlags(window) & SDL_WINDOW_INPUT_FOCUS) != 0;
    }

    bool WindowHandle::IsRelativeMouseModeEnabled() const
    {
        SDL_Window* window = ResolveWindow();

        return window != nullptr &&
            SDL_GetWindowRelativeMouseMode(window);
    }

    SDL_Window* WindowHandle::ResolveWindow() const
    {
        if (m_WindowID == 0)
            return nullptr;

        return SDL_GetWindowFromID(m_WindowID);
    }
}