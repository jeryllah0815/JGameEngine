#include "ProfilerPanel.h"

#include <implot.h>

#include "Debug/ProfileHistory.h"
#include "Debug/ProfileRecorder.h"

namespace Editor
{
    ProfilerPanel::ProfilerPanel()
        : EditorPanel("Profiler", ImVec2{600.0f, 300.0f})
    {
    }

    void ProfilerPanel::OnDraw()
    {
#if defined(JGE_ENABLE_INTERNAL_PROFILER)

        using namespace Core::Profiling;

        const bool paused = ProfileRecorder::IsPaused();

        if (ImGui::Button(paused ? "Resume" : "Pause"))
            ProfileRecorder::SetPaused(!paused);

        ImGui::SameLine();

        if (ImGui::Button("Clear"))
            ProfileHistory::Clear();

        ImGui::SameLine();

        ImGui::TextUnformatted(ProfileRecorder::IsPaused() ? "Paused" : "Recording");

        ImGui::Separator();

        // Temporary ImPlot verification
        const float values[] = {
            5.0f,
            8.0f,
            3.0f,
            7.0f,
            4.0f,
            12.0f,
            6.0f,
            9.0f,
            5.0f,
            16.0f
        };

        if (ImPlot::BeginPlot(
                "CPU Frame Time",
                ImVec2{-1.0f, 150.0f}))
        {
            ImPlot::SetupAxes("Frame", "Time (ms)");

            ImPlot::PlotLine(
                "CPU",
                values,
                IM_ARRAYSIZE(values));

            ImPlot::EndPlot();
        }

        const auto count = ProfileHistory::GetFrameCount();

        ImGui::Text("Stored frames: %zu", count);

        if (count == 0)
            return;

        const auto* frame = ProfileHistory::GetFrame(count - 1);

        ImGui::Text(
            "Frame: %llu",
            static_cast<unsigned long long>(frame->FrameNumber));

        ImGui::Text(
            "CPU time: %.3f ms",
            frame->DurationNs / 1'000'000.0);

        ImGui::Text(
            "Events: %u",
            frame->EventCount);

        ImGui::Text(
            "Dropped: %u",
            frame->DroppedEventCount);
#else
        ImGui::TextWrapped("Enable JGE_ENABLE_INTERNAL_PROFILER in CMake and rebuild.");
#endif
    }
}
