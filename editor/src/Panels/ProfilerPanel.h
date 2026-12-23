#pragma once

#include <cstddef>
#include <optional>

#include "EditorPanel.h"
#include "ProfileHierarchy.h"

namespace Editor
{
    class ProfilerPanel final : public EditorPanel
    {
    public:
        ProfilerPanel();

    protected:
        void OnDraw() override;

    private:
        ProfileHierarchy m_Hierarchy;

        std::optional<std::size_t> m_SelectedIndex;

        bool m_Scrubbing = false;
        bool m_AutoScaleY = false;
    };
}
