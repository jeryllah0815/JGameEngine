#pragma once

#include <cstddef>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Core::ECS
{
    class EntityCommandBuffer
    {
    public:
        explicit EntityCommandBuffer(Registry& registry)
            : m_Registry(registry)
        {
        }

        void DestroyEntity(Entity entity)
        {
            m_PendingDestruction.push_back(entity);
        }

        std::size_t PendingCount() const noexcept
        {
            return m_PendingDestruction.size();
        }

        std::size_t Playback()
        {
            std::size_t destroyed = 0;
            for (Entity entity : m_PendingDestruction)
            {
                if (m_Registry.DestroyEntity(entity))
                    ++destroyed;
            }

            m_PendingDestruction.clear();

            return destroyed;
        }

        EntityCommandBuffer(const EntityCommandBuffer&) = delete;
        EntityCommandBuffer& operator=(const EntityCommandBuffer&) = delete;
    private:
        Registry& m_Registry;

        std::vector<Entity> m_PendingDestruction;
    };
}
