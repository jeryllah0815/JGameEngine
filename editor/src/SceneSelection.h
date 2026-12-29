#pragma once

#include "Scene/Scene.h"

namespace Editor
{
    // Borrowed selection state. Clear this before destroying or replacing the scene.
    class SceneSelection
    {
    public:
        SceneSelection() = default;

        void Set(Core::Scene& scene, Core::SceneEntity entity)
        {
            if (!scene.Owns(entity) || !entity.IsAlive())
                return;

            m_Scene = &scene;
            m_Entity = entity;
        }

        void Clear()
        {
            m_Scene = nullptr;
            m_Entity = {};
        }

        [[nodiscard]]
        bool IsValid() const
        {
            return m_Scene && m_Entity.IsAlive();
        }

        [[nodiscard]]
        Core::SceneEntity Get() const
        {
            return IsValid() ? m_Entity : Core::SceneEntity{};
        }

        [[nodiscard]]
        Core::Scene* GetScene() const
        {
            return IsValid() ? m_Scene : nullptr;
        }

        [[nodiscard]]
        bool Matches(Core::Scene& scene, Core::SceneEntity entity) const
        {
            return m_Scene == &scene && m_Entity == entity && IsValid();
        }

        SceneSelection(const SceneSelection&) = delete;
        SceneSelection& operator=(const SceneSelection&) = delete;
        SceneSelection(SceneSelection&&) = delete;
        SceneSelection& operator=(SceneSelection&&) = delete;

    private:
        Core::Scene* m_Scene = nullptr;
        Core::SceneEntity m_Entity{};
    };
}
