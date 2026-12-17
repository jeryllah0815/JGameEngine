#include "ConsolePanel.h"

#include <algorithm>
#include <string>
#include <vector>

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
                    GetLogColor(
                        static_cast<spdlog::level::level_enum>(i)));

                ImGui::Selectable(
                    levelNames[i],
                    &m_LevelEnabled[i],
                    ImGuiSelectableFlags_NoAutoClosePopups);

                ImGui::PopStyleColor();
            }

            ImGui::EndCombo();
        }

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

        const auto messages = Core::Logger::GetRecentMessages();

        std::unordered_set<uint64_t> availableIDs;
        availableIDs.reserve(messages.size());
        
        for (const auto& message : messages)
            availableIDs.insert(message.ID);

        for (auto it = m_SelectedMessageIDs.begin(); it != m_SelectedMessageIDs.end();)
        {
            if (!availableIDs.contains(*it))
                it = m_SelectedMessageIDs.erase(it);
            else
                ++it;
        }

        if (!availableIDs.contains(m_SelectionAnchorID))
            m_SelectionAnchorID = 0;

        ImGui::SameLine();
        const bool copyVisible = ImGui::Button("Copy visible");

        ImGui::SameLine();
        ImGui::BeginDisabled(m_SelectedMessageIDs.empty());
        bool copySelected = ImGui::Button("Copy selected");
        ImGui::EndDisabled();
        
        const auto& io = ImGui::GetIO();
        if (ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) &&
            !io.WantTextInput &&
            io.KeyCtrl &&
            ImGui::IsKeyPressed(ImGuiKey_C, false))
        {
            copySelected = true;
        }

        const auto passesFilters =
            [this](const Core::LogMessage& message)
            {
                const auto level = static_cast<size_t>(message.Level);

                return
                    level < m_LevelEnabled.size() &&
                    m_LevelEnabled[level] &&
                    m_Filter.PassFilter(message.Text.c_str());
            };

        std::vector<uint64_t> visibleIDs;
        visibleIDs.reserve(messages.size());

        for (const auto& message : messages)
        {
            if (passesFilters(message))
                visibleIDs.push_back(message.ID);
        }

        ImGui::Separator();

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
                if (!passesFilters(message))
                    continue;
            
                const std::string widgetID = std::to_string(message.ID);
                ImGui::PushID(widgetID.c_str());

                const bool selected =
                    m_SelectedMessageIDs.contains(message.ID);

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
                    const auto anchor = std::find(
                        visibleIDs.begin(),
                        visibleIDs.end(),
                        m_SelectionAnchorID);

                    if (io.KeyShift && anchor != visibleIDs.end())
                    {
                        const auto clicked = std::find(
                            visibleIDs.begin(),
                            visibleIDs.end(),
                            message.ID);

                        const auto first = std::min(anchor, clicked);
                        const auto last = std::max(anchor, clicked);

                        if (!io.KeyCtrl)
                            m_SelectedMessageIDs.clear();

                        for (auto it = first; ; ++it)
                        {
                            m_SelectedMessageIDs.insert(*it);

                            if (it == last)
                                break;
                        }
                    }
                    else
                    {
                        if (io.KeyCtrl)
                        {
                            if (selected)
                                m_SelectedMessageIDs.erase(message.ID);
                            else
                                m_SelectedMessageIDs.insert(message.ID);
                        }
                        else
                        {
                            m_SelectedMessageIDs.clear();
                            m_SelectedMessageIDs.insert(message.ID);
                        }

                        m_SelectionAnchorID = message.ID;
                    }
                }

                ImGui::GetWindowDrawList()->AddText(
                    textPosition,
                    ImGui::GetColorU32(GetLogColor(message.Level)),
                    message.Text.c_str());
    
                ImGui::PopID();
            }
            
            if (followBottom)
                ImGui::SetScrollHereY(1.0f);
        }

        ImGui::EndChild();

        if (copyVisible || copySelected)
        {
            std::string clipboardText;

            // Iterate the snapshot to preserve chronological order.
            for (const auto& message : messages)
            {
                const bool include = copyVisible
                    ? passesFilters(message)
                    : m_SelectedMessageIDs.contains(message.ID);

                if (!include)
                    continue;

                if (!clipboardText.empty())
                    clipboardText += '\n';

                clipboardText += message.Text;
            }

            ImGui::SetClipboardText(clipboardText.c_str());
        }
    }
}