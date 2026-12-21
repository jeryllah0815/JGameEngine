#pragma once

#include "EditorPanel.h"

namespace Editor
{
    class HierarchyPanel final : public EditorPanel
    {
    public:
        HierarchyPanel();

    protected:
        void OnDraw() override;
    };
}
