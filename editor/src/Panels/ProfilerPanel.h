#pragma once

#include <cstddef>
#include <optional>

#include "Debug/ProfileTypes.h"
#include "EditorPanel.h"
#include "ProfileHierarchy.h"

namespace Editor
{
    class ProfilerPanel final : public EditorPanel
    {
    public:
        ProfilerPanel();

    protected:
        void OnDraw(Core::SceneEdit&) override;

    private:
#if defined(JGE_ENABLE_INTERNAL_PROFILER)
        void DrawFrameGraph(std::size_t count, bool reset);

        void DrawHierarchy(
            std::size_t frameIndex,
            const Core::Profiling::ProfileFrame& frame);
#endif

    private:
        ProfileHierarchy m_Hierarchy;

        std::optional<std::size_t> m_SelectedIndex;

        bool m_Scrubbing = false;
        bool m_AutoScaleY = true;
    };
}
