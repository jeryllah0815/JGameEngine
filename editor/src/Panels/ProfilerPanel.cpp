#include "ProfilerPanel.h"

#include <algorithm>
#include <cstddef>

#include <implot.h>

#include "Debug/ProfileHistory.h"
#include "Debug/ProfileRecorder.h"

namespace Editor
{
#if defined(JGE_ENABLE_INTERNAL_PROFILER)
    namespace
    {
        double FrameTimeMs(std::size_t index)
        {
            const auto* frame = Core::Profiling::ProfileHistory::GetFrame(index);
            return frame->DurationNs / 1'000'000.0;
        }

        void DrawFrameGraph(std::size_t count)
        {
            if (count < 2)
                return;

            if (!ImPlot::BeginPlot(
                    "CPU Frame Time",
                    ImVec2{-1.0f, 180.0f}))
                return;

            double upperMs = 20.0;

            for (std::size_t i = 0; i < count; ++i)
            {
                upperMs = std::max(upperMs,FrameTimeMs(i) * 1.1);
            }

            ImPlot::SetupAxes("History index", "Time (ms)");

            ImPlot::SetupAxisLimits(
                ImAxis_X1,
                0.0,
                static_cast<double>(count - 1),
                ImPlotCond_Always);

            ImPlot::SetupAxisLimits(
                ImAxis_Y1,
                0.0,
                upperMs,
                ImPlotCond_Always);

            constexpr double budget60 = 1000.0 / 60.0;
            constexpr double budget120 = 1000.0 / 120.0;

            ImPlotSpec horizontal;
            horizontal.Flags = ImPlotInfLinesFlags_Horizontal;

            ImPlot::PlotInfLines(
                "60 FPS budget",
                &budget60,
                1,
                horizontal);

            ImPlot::PlotInfLines(
                "120 FPS budget",
                &budget120,
                1,
                horizontal);

            const auto getPoint = [](int index, void*) -> ImPlotPoint
            {
                return {
                    static_cast<double>(index),
                    FrameTimeMs(static_cast<std::size_t>(index))
                };
            };

            ImPlot::PlotLineG(
                "CPU",
                getPoint,
                nullptr,
                static_cast<int>(count));

            ImPlot::EndPlot();
        }
    }
#endif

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

        const auto count = ProfileHistory::GetFrameCount();
        DrawFrameGraph(count);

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
