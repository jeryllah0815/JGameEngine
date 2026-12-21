#pragma once

#include "Core/base.h"

struct SDL_Window;

namespace Core
{
    class CORE_API WindowHandle
    {
    public:
        WindowHandle() = default;

        explicit WindowHandle(uint32_t windowID)
            : m_WindowID(windowID)
        {
        }

        void SetRelativeMouseMode(bool enabled);

        uint32_t GetID() const { return m_WindowID; }

        bool IsValid() const;
        bool HasInputFocus() const;
        bool IsRelativeMouseModeEnabled() const;

    private:
        SDL_Window* ResolveWindow() const;

    private:
        uint32_t m_WindowID = 0;
    };
}
