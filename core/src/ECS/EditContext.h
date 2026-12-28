#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include "ECS/ComponentHandle.h"
#include "ECS/Entity.h"
#include "ECS/EntityCommandBuffer.h"
#include "ECS/Registry.h"
#include "ECS/ComponentType.h"
#include "ECS/OperationGuard.h"

namespace Core::ECS
{
    class EditContext
    {
        struct ComponentKey
        {
            Entity Target;
            ComponentTypeID Type;

            bool operator==(const ComponentKey&) const = default;
        };

        struct ComponentKeyHash
        {
            std::size_t operator()(const ComponentKey& key) const noexcept
            {
                const auto entityHash = EntityHash{}(key.Target);
                const auto typeHash = std::hash<ComponentTypeID>{}(key.Type);

                return entityHash ^
                    (typeHash + std::size_t{0x9e3779b9u} +
                     (entityHash << 6u) + (entityHash >> 2u));
            }
        };

    public:
        explicit EditContext(Registry& registry)
            : m_Registry(registry), m_Commands(registry)
        {
        }
        ~EditContext() { m_IsBusy = true; }

        template<typename T>
        ComponentHandle<T> GetComponent(Entity entity)
        {
            static_assert(
                std::is_same_v<T, std::remove_cvref_t<T>>,
                "Use a plain component type.");

            if (m_IsBusy)
                return {};

            Detail::OperationGuard guard{m_IsBusy};

            if (!IsVisible(entity))
                return {};

            const ComponentKey key{entity, GetComponentTypeID<T>()};

            if (auto it = m_Entries.find(key); it != m_Entries.end())
            {
                if (!it->second)
                    return {};

                return ComponentHandle<T>{
                    std::static_pointer_cast<Detail::EditEntry<T>>(
                        it->second)
                };
            }

            if (!m_Registry.HasComponent<T>(entity))
                return {};

            auto entry =
                std::make_shared<Detail::EditEntry<T>>(
                    m_Registry, entity);

            m_Entries.emplace(key, entry);

            return ComponentHandle<T>{entry};
        }

        template<typename T>
        bool HasComponent(Entity entity) const
        {
            static_assert(
                std::is_same_v<T, std::remove_cvref_t<T>>,
                "Use a plain component type.");

            if (!IsVisible(entity))
                return false;

            const ComponentKey key{
                entity,
                GetComponentTypeID<T>()
            };

            if (auto it = m_Entries.find(key);
                it != m_Entries.end())
            {
                if (!it->second)
                    return false;

                const auto entry =
                    std::static_pointer_cast<Detail::EditEntry<T>>(
                        it->second);

                return entry->Resolve() != nullptr;
            }

            return m_Registry.HasComponent<T>(entity);
        }

        template<typename T>
        ComponentHandle<T> AddComponent(Entity entity, T component)
        {
            static_assert(
                std::is_same_v<T, std::remove_cvref_t<T>>,
                "Use a plain component type.");

            if (m_IsBusy)
                return{};

            Detail::OperationGuard guard{m_IsBusy};

            if (!IsVisible(entity) || HasComponent<T>(entity))
                return {};

            const ComponentKey key{
                entity,
                GetComponentTypeID<T>()
            };

            auto entry =
                std::make_shared<Detail::EditEntry<T>>(
                    m_Registry,
                    entity);

            auto [it, inserted] =
                m_Entries.try_emplace(key, nullptr);

            try
            {
                entry->Pending =
                    m_Commands.AddComponent<T>(
                        entity,
                        std::move(component));
            }
            catch (...)
            {
                if (inserted)
                    m_Entries.erase(it);

                throw;
            }

            entry->IsPending = true;
            it->second = entry;

            return ComponentHandle<T>{entry};
        }
        template<typename T>
        ComponentHandle<T> AddComponent(Entity entity)
        {
            return AddComponent<T>(entity, T{});
        }

        template<typename T>
        bool RemoveComponent(Entity entity)
        {
            if (m_IsBusy)
                return false;

            Detail::OperationGuard guard{m_IsBusy};

            if (!HasComponent<T>(entity))
                return false;

            const ComponentKey key{entity, GetComponentTypeID<T>()};
            auto [it, inserted] = m_Entries.try_emplace(key, nullptr);

            try
            {
                m_Commands.RemoveComponent<T>(entity);
            }
            catch(...)
            {
                if (inserted)
                    m_Entries.erase(it);

                throw;
            }

            // Releases the old entry, expiring its handles.
            // Null marks the component as removed in this view.
            it->second.reset();

            return true;
        }

        bool DestroyEntity(Entity entity)
        {
            if (m_IsBusy)
                return false;

            Detail::OperationGuard guard{m_IsBusy};

            if (!IsVisible(entity))
                return false;

            auto [it, inserted] = m_Destroyed.insert(entity);
            (void)inserted;

            try
            {
                m_Commands.DestroyEntity(entity);
            }
            catch (...)
            {
                m_Destroyed.erase(it);
                throw;
            }

            std::erase_if(
                m_Entries,
                [entity](const auto& pair)
                {
                    return pair.first.Target == entity;
                });

            return true;
        }

        std::size_t PendingCount() const noexcept
        {
            return m_Commands.PendingCount();
        }

        std::size_t Playback()
        {
            if (m_IsBusy || !m_Registry.CanModifyStructure())
                return 0;

            Detail::OperationGuard guard{m_IsBusy};

            // All context handles expire at this boundary.
            m_Entries.clear();
            m_Destroyed.clear();

            return m_Commands.Playback();
        }

        EditContext(const EditContext&) = delete;
        EditContext& operator=(const EditContext&) = delete;

    private:
        bool IsVisible(Entity entity) const
        {
            return m_Registry.IsAlive(entity) &&
                   !m_Destroyed.contains(entity);
        }

        bool m_IsBusy = false;

        Registry& m_Registry;
        EntityCommandBuffer m_Commands;

        std::unordered_map<
            ComponentKey,
            std::shared_ptr<Detail::EditEntryBase>,
            ComponentKeyHash
        > m_Entries;

        std::unordered_set<Entity, EntityHash> m_Destroyed;
    };
}
