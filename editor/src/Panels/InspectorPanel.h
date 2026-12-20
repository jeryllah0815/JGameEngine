#pragma once

#include "EditorPanel.h"

namespace Editor
{
    class InspectorPanel final : public EditorPanel
    {
    public:
        InspectorPanel();

    protected:
        void OnDraw() override;
    };
}
