#include "pch.h"
#include "Input.h"

namespace Core
{
    std::array<bool, Key::Count> Input::s_CurrentKeys = { false };
    std::array<bool, 5> Input::s_CurrentMouseButtons = { false };
    float Input::s_MouseX = 0.0f;
    float Input::s_MouseY = 0.0f;
    float Input::s_MouseDeltaX = 0.0f;
    float Input::s_MouseDeltaY = 0.0f;

    bool Input::IsKeyPressed(KeyCode key)
    {
        if (key >= s_CurrentKeys.size())
            return false;

        return s_CurrentKeys[key];
    }

    void Input::UpdateKeyState(KeyCode key, bool isPressed)
    {
        if (key >= s_CurrentKeys.size())
            return;

        s_CurrentKeys[key] = isPressed;
    }

    bool Input::IsMouseButtonPressed(MouseCode button)
    {
        if (button == 0 || button > s_CurrentMouseButtons.size())
            return false;
        
        return s_CurrentMouseButtons[button - 1];
    }

    void Input::UpdateMouseButtonState(MouseCode button, bool isPressed)
    {
        if (button == 0 || button > s_CurrentMouseButtons.size())
            return;

        s_CurrentMouseButtons[button-1] = isPressed;
    }

    void Input::BeginFrame()
    {
        ResetMouseDelta();
    }

    void Input::ResetPressedState()
    {
        s_CurrentKeys.fill(false);
        s_CurrentMouseButtons.fill(false);

        ResetMouseDelta();
    }

    void Input::ResetMouseDelta()
    {
        s_MouseDeltaX = 0.0f;
        s_MouseDeltaY = 0.0f;
    }
    
    void Input::AccumulateMouseDelta(float x, float y)
    {
        s_MouseDeltaX += x;
        s_MouseDeltaY += y;
    }
}