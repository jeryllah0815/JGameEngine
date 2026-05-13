#include "pch.h"
#include "Input.h"

namespace Core
{
    std::array<bool, Key::Count> Input::s_CurrentKeys = { false };
    std::array<bool, 5> Input::s_CurrentMouseButtons = { false };
    float Input::s_MouseX = 0.0f;
    float Input::s_MouseY = 0.0f;
}