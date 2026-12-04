#pragma once
#include <array>
#include "Core/base.h"
#include "KeyCodes.h"
#include "MouseCodes.h"
namespace Core
{
    class CORE_API Input
    {
    public:
        static bool IsKeyPressed(KeyCode key) { return s_CurrentKeys[key]; }
        static bool IsMouseButtonPressed(MouseCode button) { return s_CurrentMouseButtons[button - 1]; }
        static std::pair<float, float> GetMousePosition() { return { s_MouseX, s_MouseY }; }
        
        static void UpdateKeyState(KeyCode key, bool isPressed) { s_CurrentKeys[key] = isPressed; }
        static void UpdateMouseButtonState(MouseCode button, bool isPressed) { s_CurrentMouseButtons[button - 1] = isPressed; }
        static void UpdateMousePosition(float x, float y) { s_MouseX = x; s_MouseY = y; }
    private:
        static std::array<bool, Key::Count> s_CurrentKeys;
        static std::array<bool, 5> s_CurrentMouseButtons;
        static float s_MouseX;
        static float s_MouseY;
    };
}