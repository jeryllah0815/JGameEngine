#pragma once

#include "EditorPanel.h"

namespace Editor
{
    class ProfilerPanel final : public EditorPanel
    {
    public:
        ProfilerPanel();

    protected:
        void OnDraw() override;
    };
}
