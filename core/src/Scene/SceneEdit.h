#pragma once

#include <cstddef>

#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Editing/EditContext.h"
#include "Scene/Scene.h"

namespace Core
{
    class SceneEdit
    {
        friend class Scene;
    public:
        template<typename T, typename... Args>
        ECS::ComponentHandle<T> AddComponent(SceneEntity entity, Args&&... args)
        {
            if(!Owns(entity))
                return {};

            return m_EditContext.AddComponent<T>(
                entity.m_Entity,
                T{std::forward<Args>(args)...});
        }

        template<typename T>
        bool RemoveComponent(SceneEntity entity)
        {
            return Owns(entity) && m_EditContext.RemoveComponent<T>(entity.m_Entity);
        }


        template <typename T>
        [[nodiscard]]
        ECS::ComponentHandle<T> GetComponent(SceneEntity entity)
        {
            if (!Owns(entity))
                return {};

            return m_EditContext.GetComponent<T>(entity.m_Entity);
        }

        template <typename T>
        [[nodiscard]]
        bool HasComponent(SceneEntity entity) const
        {
            return Owns(entity) && m_EditContext.HasComponent<T>(entity.m_Entity);
        }

        bool DestroyEntity(SceneEntity entity)
        {
            return Owns(entity) && m_EditContext.DestroyEntity(entity.m_Entity);
        }

        [[nodiscard]]
        std::size_t PendingCount() const noexcept
        {
            return m_EditContext.PendingCount();
        }

        std::size_t Playback()
        {
            return m_EditContext.Playback();
        }

        SceneEdit(const SceneEdit&) = delete;
        SceneEdit& operator=(const SceneEdit&) = delete;
        SceneEdit(SceneEdit&&) = delete;
        SceneEdit& operator=(SceneEdit&&) = delete;
    private:
        explicit SceneEdit(Scene& scene)
            : m_Scene(scene)
            , m_EditContext(scene.m_Registry)
        {
        }

        bool Owns(SceneEntity entity) const noexcept
        {
            return entity.m_Registry == &m_Scene.m_Registry;
        }
    private:
        Scene& m_Scene;
        ECS::EditContext m_EditContext;
    };

    inline SceneEdit Scene::BeginEdit()
    {
        return SceneEdit{*this};
    }
}
