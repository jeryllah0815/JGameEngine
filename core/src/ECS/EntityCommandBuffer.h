#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Core::ECS
{
    template<typename T>
    class DeferredComponent
    {
        friend class EntityCommandBuffer;
    public:
        DeferredComponent() = default;
        T* Get() const noexcept
        {
            auto value = m_Value.lock();
            return value.get();
        }
        bool IsValid() const noexcept { return !m_Value.expired(); }
        explicit operator bool() const noexcept { return IsValid(); }
        T* operator->() const { return Get(); }
        T& operator*() const { return *Get(); }
    private:
    explicit DeferredComponent(const std::shared_ptr<T>& value)
    : m_Value(value) { }
    private:
        std::weak_ptr<T> m_Value;
    };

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
        DeferredComponent<T> AddComponent(Entity entity, T component)
        {
            auto value = std::make_shared<T>(std::move(component));
            DeferredComponent<T> handle{value};
            m_Pending.emplace_back(
                [entity, value = std::move(value)]
                (Registry& registry)
                {
                    return registry.EmplaceComponent<T>(entity, std::move(*value)) != nullptr;
                }
            );
            return handle;
        }

        template<typename T>
        [[nodiscard]] DeferredComponent<T> AddComponent(Entity entity)
        {
            return AddComponent<T>(entity, T{});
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
            if (!m_Registry.CanModifyStructure() || m_Pending.empty() || !m_Playing.empty())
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
