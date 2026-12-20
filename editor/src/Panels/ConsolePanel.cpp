#include "ConsolePanel.h"

#include <algorithm>
#include <string>

#include "Debug/Logger.h"

namespace Editor
{
    namespace
    {
        ImVec4 GetLogColor(spdlog::level::level_enum level)
        {
            switch (level)
            {
                case spdlog::level::trace:
                    return {0.70f, 0.70f, 0.70f, 1.0f};

                case spdlog::level::debug:
                    return {0.35f, 0.75f, 1.00f, 1.0f};

                case spdlog::level::info:
                    return {0.40f, 0.85f, 0.40f, 1.0f};

                case spdlog::level::warn:
                    return {1.00f, 0.80f, 0.20f, 1.0f};

                case spdlog::level::err:
                    return {1.00f, 0.35f, 0.35f, 1.0f};

                case spdlog::level::critical:
                    return {1.00f, 0.25f, 0.65f, 1.0f};

                default:
                    return ImGui::GetStyleColorVec4(ImGuiCol_Text);
            }
        }
    }
    ConsolePanel::ConsolePanel()
    : EditorPanel("Console", ImVec2{900.0f, 250.0f})
    {
    }

    void ConsolePanel::OnDraw()
    {
        DrawToolbar();

        const auto messages = Core::Logger::GetRecentMessages();

        PruneSelection(messages);

        ImGui::SameLine();

        if (ImGui::Button("Copy visible"))
            CopyMessages(messages, false);

        ImGui::SameLine();

        ImGui::BeginDisabled(m_SelectedMessageIDs.empty());
        
        const bool copySelected = ImGui::Button("Copy selected");
        
        ImGui::EndDisabled();
        
        const auto& io = ImGui::GetIO();
        
        const bool copyShortcut = 
            ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) &&
            !io.WantTextInput &&
            io.KeyCtrl &&
            ImGui::IsKeyPressed(ImGuiKey_C, false);

        if (copySelected || copyShortcut)
            CopyMessages(messages, true);


        ImGui::Separator();
        
        DrawMessages(messages);
    }

    void ConsolePanel::DrawLevelFilter()
    {
        constexpr std::array<const char*, 6> levelNames{
            "Trace",
            "Debug",
            "Info",
            "Warning",
            "Error",
            "Critical"
        };

        ImGui::SetNextItemWidth(120.0f);
        if (ImGui::BeginCombo("##severity", "Log Level"))
        {
            for (size_t i = 0; i < levelNames.size(); ++i)
            {
                ImGui::PushStyleColor(
                    ImGuiCol_Text,
                    GetLogColor(static_cast<spdlog::level::level_enum>(i)));

                ImGui::Selectable(
                    levelNames[i],
                    &m_LevelEnabled[i],
                    ImGuiSelectableFlags_NoAutoClosePopups);

                ImGui::PopStyleColor();
            }

            ImGui::EndCombo();
        }

    }

    void ConsolePanel::DrawToolbar()
    {
        DrawLevelFilter();

        ImGui::SameLine();
        ImGui::TextDisabled("|");

        ImGui::SameLine();
        ImGui::TextUnformatted("Filter");
        
        ImGui::SameLine();
        m_Filter.Draw("##Filter", 200.0f);

        ImGui::SameLine();
        ImGui::Checkbox("Auto-scroll", &m_AutoScroll);

        ImGui::SameLine();
        if (ImGui::Button("Clear"))
        {
            Core::Logger::ClearRecentMessages();
            m_SelectedMessageIDs.clear();
            m_SelectionAnchorID = 0;
        }
    }

    void ConsolePanel::DrawMessages(std::span<const Core::LogMessage> messages)
    {
        if (ImGui::BeginChild(
                "LogOutput",
                ImVec2{0.0f, 0.0f},
                ImGuiChildFlags_None,
                ImGuiWindowFlags_HorizontalScrollbar))
        {
            const bool followBottom =
                m_AutoScroll &&
                ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 1.0f;

            for (const auto& message : messages)
            {
                if (!MatchesFilters(message))
                    continue;

                const std::string widgetID = std::to_string(message.ID);

                ImGui::PushID(widgetID.c_str());

                const bool selected = m_SelectedMessageIDs.contains(message.ID);

                const ImVec2 textSize = ImGui::CalcTextSize(
                    message.Text.c_str(),
                    nullptr,
                    false);

                const ImVec2 rowSize{
                    std::max(
                        ImGui::GetContentRegionAvail().x,
                        textSize.x),
                    std::max(
                        ImGui::GetTextLineHeight(),
                        textSize.y)
                };

                const ImVec2 textPosition =
                    ImGui::GetCursorScreenPos();

                if (ImGui::Selectable(
                        "##Message",
                        selected,
                        ImGuiSelectableFlags_None,
                        rowSize))
                {
                    HandleSelection(message.ID, messages);
                }

                if (ImGui::IsItemVisible())
                {
                    ImGui::GetWindowDrawList()->AddText(
                        textPosition,
                        ImGui::GetColorU32(GetLogColor(message.Level)),
                        message.Text.c_str());
                }

                ImGui::PopID();
            }

            if (followBottom)
                ImGui::SetScrollHereY(1.0f);
        }

        ImGui::EndChild();
    }

    void ConsolePanel::HandleSelection(
        uint64_t messageID,
        std::span<const Core::LogMessage> messages)
    {
        const auto& io = ImGui::GetIO();

        if (io.KeyShift && m_SelectionAnchorID != 0)
        {
            const auto anchor = std::find_if(
                messages.begin(),
                messages.end(),
                [this](const Core::LogMessage& message)
                {
                    return message.ID == m_SelectionAnchorID &&
                        MatchesFilters(message);
                });

            if (anchor != messages.end())
            {
                const uint64_t first = std::min(
                    m_SelectionAnchorID,
                    messageID);

                const uint64_t last = std::max(
                    m_SelectionAnchorID,
                    messageID);

                if (!io.KeyCtrl)
                    m_SelectedMessageIDs.clear();

                for (const auto& message : messages)
                {
                    if (message.ID < first)
                        continue;

                    if (message.ID > last)
                        break;

                    if (MatchesFilters(message))
                        m_SelectedMessageIDs.insert(message.ID);
                }

                return;
            }
        }

        if (io.KeyCtrl)
        {
            if (m_SelectedMessageIDs.contains(messageID))
                m_SelectedMessageIDs.erase(messageID);
            else
                m_SelectedMessageIDs.insert(messageID);
        }
        else
        {
            m_SelectedMessageIDs.clear();
            m_SelectedMessageIDs.insert(messageID);
        }

        m_SelectionAnchorID = messageID;
    }

    void ConsolePanel::PruneSelection(std::span<const Core::LogMessage> messages)
    {
        if (messages.empty())
        {
            m_SelectedMessageIDs.clear();
            m_SelectionAnchorID = 0;
            return;
        }

        const uint64_t oldestID = messages.front().ID;

        std::erase_if(
            m_SelectedMessageIDs,
            [oldestID](uint64_t id)
            {
                return id < oldestID;
            });

        if (m_SelectionAnchorID < oldestID)
            m_SelectionAnchorID = 0;
    }

    void ConsolePanel::CopyMessages(
        std::span<const Core::LogMessage> messages,
        bool selectedOnly) const
    {
        std::string clipboardText;

        for (const auto& message : messages)
        {
            const bool include = selectedOnly
                ? m_SelectedMessageIDs.contains(message.ID)
                : MatchesFilters(message);

            if (!include)
                continue;

            if (!clipboardText.empty())
                clipboardText += '\n';

            clipboardText += message.Text;
        }

        if (!clipboardText.empty())
            ImGui::SetClipboardText(clipboardText.c_str());
    }

    bool ConsolePanel::MatchesFilters(const Core::LogMessage& message) const
    {
        const auto level = static_cast<size_t>(message.Level);

        return
            level < m_LevelEnabled.size() &&
            m_LevelEnabled[level] &&
            m_Filter.PassFilter(message.Text.c_str());
    }
}