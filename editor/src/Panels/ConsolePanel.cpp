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
        m_Filter.Draw("Filter", 200.0f);

        ImGui::SameLine();
        ImGui::Checkbox("Auto-scroll", &m_AutoScroll);

        ImGui::SameLine();
        if (ImGui::Button("Clear"))
        {
            Core::Logger::ClearRecentMessages();
            m_SelectedMessageIDs.clear();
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
                if (!m_Filter.PassFilter(message.Text.c_str()))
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
                const bool include =
                    copyVisible
                        ? m_Filter.PassFilter(message.Text.c_str())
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