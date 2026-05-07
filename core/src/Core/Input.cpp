#include "pch.h"
#include "Input.h"

namespace Core
{
    std::array<bool, Key::Count> Input::s_CurrentKeys = { false };
}