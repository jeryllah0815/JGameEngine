#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>

#include "ECS/Commands/EntityCommandBuffer.h"
#include "ECS/ComponentType.h"
#include "ECS/Detail/EditEntry.h"
#include "ECS/Detail/OperationGuard.h"
#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Core::ECS
{
    // Provides immediate visibility of deferred edits within this context.
    // Borrows a Registry, which must outlive the context.
    //
    // Owns its command buffer and component tracking entries.
    // Handles expire when their entries are removed or playback is accepted.
    // Recursive operations that modify tracking state are rejected.
    class EditContext
    {
        struct ComponentKey
        {
            Entity Target;
            ComponentTypeID Type;
        };

        struct TrackedComponent
        {
            ComponentTypeID Type;
            std::shared_ptr<Detail::EditEntryBase> Entry;
        };

        using EntryMap = std::unordered_multimap<
            Entity,
            TrackedComponent,
            EntityHash
        >;

        auto FindEntry(this auto& self, const ComponentKey& key)
        {
            const auto [first, last] = self.m_Entries.equal_range(key.Target);

            for (auto it = first; it != last; ++it)
            {
                if (it->second.Type == key.Type)
                    return it;
            }

            return self.m_Entries.end();
        }

        std::pair<EntryMap::iterator, bool> TryEntry(const ComponentKey& key)
        {
            auto it = FindEntry(key);

            if (it != m_Entries.end())
                return {it, false};

            return {
                m_Entries.emplace(
                    key.Target,
                    TrackedComponent{key.Type, nullptr}),
                true
            };
        }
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

            if (auto it = FindEntry(key); it != m_Entries.end())
            {
                if (!it->second.Entry)
                    return {};

                return ComponentHandle<T>{
                    std::static_pointer_cast<Detail::EditEntry<T>>(
                        it->second.Entry)
                };
            }

            if (!m_Registry.HasComponent<T>(entity))
                return {};

            auto entry =
                std::make_shared<Detail::EditEntry<T>>(
                    m_Registry, entity);

            m_Entries.emplace(entity, TrackedComponent{key.Type, entry});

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

            if (auto it = FindEntry(key); it != m_Entries.end())
            {
                if (!it->second.Entry)
                    return false;

                const auto* entry =
                    static_cast<Detail::EditEntry<T>*>(
                        it->second.Entry.get());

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

            auto [it, inserted] = TryEntry(key);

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
            it->second.Entry = entry;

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
            auto [it, inserted] = TryEntry(key);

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
            it->second.Entry.reset();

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

            m_Entries.erase(entity);

            return true;
        }

        [[nodiscard]]
        bool Reserve(
            std::size_t commandCount,
            std::size_t entryCount,
            std::size_t destroyedCount)
        {
            if (m_IsBusy)
                return false;

            Detail::OperationGuard guard{m_IsBusy};

            if (!m_Commands.Reserve(commandCount))
                return false;

            m_Entries.reserve(entryCount);
            m_Destroyed.reserve(destroyedCount);

            return true;
        }

        std::size_t PendingCount() const noexcept
        {
            return m_Commands.PendingCount();
        }

        std::size_t Playback()
        {
            if (m_IsBusy || !m_Commands.CanPlayback())
                return 0;

            Detail::OperationGuard guard{m_IsBusy};

            // All context handles expire at this boundary.
            m_Entries.clear();
            m_Destroyed.clear();

            return m_Commands.Playback();
        }

        EditContext(const EditContext&) = delete;
        EditContext& operator=(const EditContext&) = delete;
        EditContext(EditContext&&) = delete;
        EditContext& operator=(EditContext&&) = delete;
    private:
        bool IsVisible(Entity entity) const
        {
            return m_Registry.IsAlive(entity) &&
                   !m_Destroyed.contains(entity);
        }

        bool m_IsBusy = false;

        Registry& m_Registry;
        EntityCommandBuffer m_Commands;

        EntryMap m_Entries;

        std::unordered_set<Entity, EntityHash> m_Destroyed;
    };
}
