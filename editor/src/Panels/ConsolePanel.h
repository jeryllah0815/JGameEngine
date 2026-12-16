#pragma once

#include <imgui.h>

namespace Editor
{
    class ConsolePanel
    {
    public:
        void Draw();
    private:
        ImGuiTextFilter m_Filter;
        bool m_AutoScroll = true;
    };
}