#pragma once

#include "ECS/Registry.h"
#include "Scene/SceneEntity.h"

namespace Core
{
    class SceneEdit;

    class Scene
    {
        friend class SceneEdit;
    public:
        Scene() = default;

        [[nodiscard]]
        SceneEntity CreateEntity()
        {
            const auto id = m_Registry.CreateEntity();
            if (id == ECS::Entity{})
                return {};

            return SceneEntity{m_Registry, id};
        }

        bool DestroyEntity(SceneEntity entity)
        {
            return entity.m_Registry == &m_Registry && m_Registry.DestroyEntity(entity.m_Entity);
        }

        template<typename... Components, typename Func>
        void ForEach(Func&& callback)
        {
            m_Registry.ForEach<Components...>(
                [&](ECS::Entity id, auto&... values)
                {
                    callback(SceneEntity{m_Registry, id}, values...);
                }
            );
        }

        [[nodiscard]]
        bool Owns(Core::SceneEntity entity) const noexcept
        {
            return entity.m_Registry == &m_Registry;
        }

        [[nodiscard]]
        inline SceneEdit BeginEdit();

        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;
        Scene(Scene&&) = delete;
        Scene& operator=(Scene&&) = delete;

    private:
        ECS::Registry m_Registry;
    };
}
