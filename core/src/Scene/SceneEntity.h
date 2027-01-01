#pragma once

#include <type_traits>
#include <utility>

#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Core
{
    // A small handle that uses an entity owned by a particular scene
    // Stores registry which owns the entity and which EntityID it refers to.
    class SceneEntity
    {
        friend class Scene;
        friend class SceneEdit;
    public:
        SceneEntity() = default;

        template <typename T, typename... Args>
        T* AddComponent(Args&&... args)
        {
            if (!m_Registry)
                return nullptr;
            return m_Registry->EmplaceComponent<T>(m_Entity, std::forward<Args>(args)...);
        }

        template<typename T>
        bool RemoveComponent()
        {
            return m_Registry && m_Registry->RemoveComponent<T>(m_Entity);
        }

        [[nodiscard]]
        bool IsAlive() const noexcept
        {
            return m_Registry && m_Registry->IsAlive(m_Entity);
        }

        template <typename T>
        [[nodiscard]]
        bool HasComponent() const
        {
            return m_Registry && m_Registry->HasComponent<T>(m_Entity);
        }
        template<typename T>
        [[nodiscard]]
        auto GetComponent(this auto&& self)
        {
            using Self = std::remove_reference_t<decltype(self)>;

            if constexpr (std::is_const_v<Self>)
            {
                return self.m_Registry ?
                    std::as_const(*self.m_Registry).template
                        GetComponent<T>(self.m_Entity)
                    : nullptr;
            }
            else
            {
                return self.m_Registry ?
                    self.m_Registry->template
                        GetComponent<T>(self.m_Entity)
                    : nullptr;
            }
        }

        bool operator==(const SceneEntity&) const = default;
    private:
        SceneEntity(ECS::Registry& registry, ECS::Entity entity)
        : m_Registry(&registry), m_Entity(entity)
        {
        }
    private:
        ECS::Registry* m_Registry = nullptr;
        ECS::Entity m_Entity{};
    };
}
