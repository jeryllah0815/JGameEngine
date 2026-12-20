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
        static void BeginFrame();
        static void ResetPressedState();
        static void ResetMouseDelta();
        static void AccumulateMouseDelta(float x, float y);

        static void UpdateKeyState(KeyCode key, bool isPressed);
        static void UpdateMouseButtonState(MouseCode button, bool isPressed);
        static void UpdateMousePosition(float x, float y)
        {
            s_MouseX = x;
            s_MouseY = y;
        }

        static bool IsKeyPressed(KeyCode key);
        static bool IsMouseButtonPressed(MouseCode button);
        static std::pair<float, float> GetMousePosition() { return {s_MouseX, s_MouseY}; }
        static std::pair<float, float> GetMouseDelta() { return {s_MouseDeltaX, s_MouseDeltaY}; }

    private:
        static std::array<bool, Key::Count> s_CurrentKeys;
        static std::array<bool, 5> s_CurrentMouseButtons;
        static float s_MouseX;
        static float s_MouseY;
        static float s_MouseDeltaX;
        static float s_MouseDeltaY;
    };
}
