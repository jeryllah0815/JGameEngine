#include "ConsolePanel.h"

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
        const bool copy = ImGui::Button("Copy");

        ImGui::Separator();

        const auto messages = Core::Logger::GetRecentMessages();

        if (ImGui::BeginChild(
                "LogOutput",
                ImVec2{0.0f, 0.0f},
                ImGuiChildFlags_None,
                ImGuiWindowFlags_HorizontalScrollbar))
        {
            const bool followBottom =
                m_AutoScroll &&
                ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 1.0f;

            if (copy)
                ImGui::LogToClipboard();

            for (const auto& message : messages)
            {
                if (!m_Filter.PassFilter(message.Text.c_str()))
                    continue;
            
                ImGui::PushStyleColor(
                    ImGuiCol_Text,
                    GetLogColor(message.Level));

                ImGui::TextUnformatted(message.Text.c_str());
                ImGui::PopStyleColor();
            }

            if (copy)
                ImGui::LogFinish();

            if (followBottom)
                ImGui::SetScrollHereY(1.0f);
        }

        ImGui::EndChild();
    }
}