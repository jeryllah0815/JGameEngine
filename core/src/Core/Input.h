#pragma once
#include <array>
#include "base.h"
#include "KeyCodes.h"

namespace Core
{
    class CORE_API Input
    {
    public:
        static bool IsKeyPressed(Key::KeyCode key) { return s_CurrentKeys[key]; }
        static void UpdateKeyState(Key::KeyCode key, bool isPressed) { s_CurrentKeys[key] = isPressed; }
    private:
        static std::array<bool, Key::Count> s_CurrentKeys;
    };
}