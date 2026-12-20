#pragma once

#include <cstdint>
#include <unordered_set>
#include <array>
#include <span>

#include "EditorPanel.h"

namespace Core
{
    struct LogMessage;
}

namespace Editor
{
    class ConsolePanel final : public EditorPanel
    {
    public:
        ConsolePanel();
    protected:
        void OnDraw() override;
    private:
        void DrawLevelFilter();
        void DrawToolbar();
        void DrawMessages(std::span<const Core::LogMessage> messages);
        void HandleSelection(uint64_t messageID, std::span<const Core::LogMessage> messages);
        void PruneSelection(std::span<const Core::LogMessage> messages);
        void CopyMessages(std::span<const Core::LogMessage> messages, bool selectedOnly) const;

        bool MatchesFilters(const Core::LogMessage& message) const;
    private:
        ImGuiTextFilter m_Filter;
        std::array<bool, 6> m_LevelEnabled{
            true, true, true, true, true, true
        };

        std::unordered_set<uint64_t> m_SelectedMessageIDs;
        uint64_t m_SelectionAnchorID = 0;
        
        bool m_AutoScroll = true;
    };
}