#pragma once

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Core::ECS
{
    class EntityCommandBuffer
    {
    using Command = std::move_only_function<bool(Registry&)>;
    public:
        explicit EntityCommandBuffer(Registry& registry)
            : m_Registry(registry)
        {
        }

        void DestroyEntity(Entity entity)
        {
            m_Pending.emplace_back(
                [entity](Registry& registry)
                {
                    return registry.DestroyEntity(entity);
                }
            );
        }

        template<typename T>
        void AddComponent(Entity entity, T component)
        {
            //mutable lets us move value (the captured component) into registry storage
            m_Pending.emplace_back(
                [entity, value = std::move(component)]
                (Registry& registry) mutable
                {
                    return registry.EmplaceComponent<T>(entity, std::move(value)) != nullptr;
                }
            );
        }

        template<typename T>
        void RemoveComponent(Entity entity)
        {
            m_Pending.emplace_back(
                [entity](Registry& registry)
                {
                    return registry.RemoveComponent<T>(entity);
                }
            );
        }

        template<typename... Components>
        void CreateEntity(Components... components)
        {
            m_Pending.emplace_back(
                [... values = std::move(components)]
                (Registry& registry) mutable
                {
                    const Entity entity = registry.CreateEntity();

                    if (entity == Entity{})
                        return false;

                    try
                    {
                        if (((registry.EmplaceComponent<Components>(
                                entity,
                                std::move(values)) != nullptr) && ...))
                        {
                            return true;
                        }
                    }
                    catch(...)
                    {
                        registry.DestroyEntity(entity);
                        throw;
                    }

                    registry.DestroyEntity(entity);

                    return false;
                }
            );
        }

        std::size_t PendingCount() const noexcept
        {
            return m_Pending.size();
        }

        std::size_t Playback()
        {
            if (m_Pending.empty() || !m_Playing.empty())
                return 0;

            m_Playing.swap(m_Pending);

            std::size_t applied = 0;

            try
            {
                for (auto& command : m_Playing)
                {
                    if (command(m_Registry))
                        ++applied;
                }
            }
            catch(...)
            {
                m_Playing.clear();
                throw;
            }

            m_Playing.clear();

            return applied;
        }

        EntityCommandBuffer(const EntityCommandBuffer&) = delete;
        EntityCommandBuffer& operator=(const EntityCommandBuffer&) = delete;
    private:
        Registry& m_Registry;

        std::vector<Command> m_Pending;
        std::vector<Command> m_Playing;
    };
}
