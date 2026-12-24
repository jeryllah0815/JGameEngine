#pragma once

#include <unordered_map>
#include <utility>

#include "ECS/Entity.h"
#include "ECS/IComponentStorage.h"

namespace Core::ECS
{
    template<typename T>
    class ComponentStorage : public IComponentStorage
    {
    public:
        T* Add(Entity entity, const T& component) { return Emplace(entity, component).second; }

        template<typename... Args>
        T* Emplace(Entity entity, Args&&... args)
        {
            auto [it, inserted] = m_Components.try_emplace(entity, std::forward<Args>(args)...);
            return inserted ? &it->second : nullptr;
        }

        bool Remove(Entity entity) override
        {
            return m_Components.erase(entity) > 0;
        }

        T* Get(Entity entity)
        {
            auto it = m_Components.find(entity);
            return it != m_Components.end() ? &it->second : nullptr;
        }

        const T* Get(Entity entity) const
        {
            auto it = m_Components.find(entity);
            return it != m_Components.end() ? &it->second : nullptr;
        }

        bool Has(Entity entity) const
        {
            return m_Components.find(entity) != m_Components.end();
        }
    private:
        std::unordered_map<Entity, T> m_Components;
    };
}
