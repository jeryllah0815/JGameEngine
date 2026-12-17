#pragma once

#include <cstdint>
#include <unordered_set>
#include <array>

#include "EditorPanel.h"

namespace Editor
{
    class ConsolePanel final : public EditorPanel
    {
    public:
        ConsolePanel();
    protected:
        void OnDraw() override;
    private:
        ImGuiTextFilter m_Filter;
        bool m_AutoScroll = true;
        std::unordered_set<uint64_t> m_SelectedMessageIDs;
        std::array<bool, 6> m_LevelEnabled{
            true, true, true, true, true, true
        };

        uint64_t m_SelectionAnchorID = 0;
    };
}