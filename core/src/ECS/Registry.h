#pragma once

#include <cstdint>
#include <limits>
#include <memory>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>
#include <vector>

#include "ECS/ComponentStorage.h"
#include "ECS/Entity.h"
#include "ECS/IComponentStorage.h"

namespace Core::ECS
{
    class Registry
    {
    public:
        Entity CreateEntity()
        {
            if (!m_FreeIndices.empty()) //Recycle free indices
            {
                const auto index = m_FreeIndices.back();
                m_FreeIndices.pop_back();

                auto& slot = m_Slots[index];
                slot.Alive = true;

                // Note: Generation is incremented during destruction
                return {index, slot.Generation};
            }

            if (m_Slots.size() > (std::numeric_limits<std::uint32_t>::max)())
            {
                return {};
            }

            const auto index = static_cast<std::uint32_t>(m_Slots.size());
            m_Slots.push_back(EntitySlot{1, true});

            return {index, 1};
        }
        bool IsAlive(Entity entity) const
        {
            if (entity.Index == 0 || entity.Index >= m_Slots.size())
                return false;

            const auto& slot = m_Slots[entity.Index];

            return slot.Alive && slot.Generation == entity.Generation;
        }
        bool DestroyEntity(Entity entity)
        {
            if (!IsAlive(entity))
                return false;

            m_Slots[entity.Index].Alive = false;
            for (auto& [key, storage] : m_Storages)
                storage->Remove(entity);

            auto& slot = m_Slots[entity.Index];

            //Increment generation
            if (slot.Generation < (std::numeric_limits<std::uint32_t>::max)())
            {
                ++slot.Generation;
                m_FreeIndices.push_back(entity.Index);
            }

            return true;
        }

        template<typename T>
        T* AddComponent(Entity entity)
        {
            return EmplaceComponent<T>(entity);
        }
        template<typename T>
        T* AddComponent(Entity entity, const T& component)
        {
            return EmplaceComponent<T>(entity, component);
        }
        template<typename T, typename... Args>
        T* EmplaceComponent(Entity entity, Args&&... args)
        {
            if (!IsAlive(entity))
                return nullptr;

            auto& storage = GetOrCreateStorage<T>();
            return storage.Emplace(entity, std::forward<Args>(args)...);
        }
        template<typename T>
        auto GetComponent(this auto& self, Entity entity)
        {
            auto* storage = self.template FindStorage<T>();
            return storage ? storage->Get(entity) : nullptr;
        }
        template<typename T>
        bool HasComponent(Entity entity) const
        {
            const auto* storage = FindStorage<T>();
            return storage && storage->Has(entity);
        }
        template<typename T>
        bool RemoveComponent(Entity entity)
        {
            auto* storage = FindStorage<T>();
            return storage && storage->Remove(entity);
        }
        template<typename T, typename Func>
        void ForEach(this auto& self, Func&& callback)
        {
            auto* storage = self.template FindQueryStorage<T>();

            if (storage)
                storage->ForEach(callback);
        }
        template<typename A, typename B, typename Func>
        void ForEach(this auto& self, Func&& callback)
        {
            static_assert(!std::is_same_v<std::remove_const_t<A>, std::remove_const_t<B>>,
                "Query two different component types");

            auto* first = self.template FindQueryStorage<A>();
            auto* second = self.template FindQueryStorage<B>();

            if (!first || !second)
                return;

            if (first->Size() <= second->Size())
            {
                first->ForEach(
                    [&](Entity entity, auto& a)
                    {
                        if (auto* b = second->Get(entity))
                            callback(entity, a, *b);
                    }
                );
            }
            else
            {
                second->ForEach(
                    [&](Entity entity, auto& b)
                    {
                        if (auto* a = first->Get(entity))
                            callback(entity, *a, b);
                    }
                );
            }
        }
    private:
        template<typename T>
        auto FindQueryStorage(this auto& self)
        {
            // remove const as both refer to same underlying component storage
            using Component = std::remove_const_t<T>;

            if constexpr (std::is_const_v<T>)
                return std::as_const(self).template FindStorage<Component>();
            else
                return self.template FindStorage<Component>();
        }
        template<typename T>
        static std::type_index StorageKey()
        {
            static_assert(std::is_same_v<T, std::remove_cvref_t<T>>,
                "Use a plain component type.");

            return std::type_index{typeid(T)};
        }
        template<typename T, typename Self>
        auto FindStorage(this Self& self)
        {
            using Storage = std::conditional_t<
                std::is_const_v<Self>,
                const ComponentStorage<T>,
                ComponentStorage<T>
            >;

            auto it = self.m_Storages.find(StorageKey<T>());

            return it != self.m_Storages.end()
                ? static_cast<Storage*>(it->second.get())
                : nullptr;
        }
        template<typename T>
        ComponentStorage<T>& GetOrCreateStorage()
        {

            const std::type_index key = StorageKey<T>();

            auto it = m_Storages.find(key);

            if (it == m_Storages.end())
            {
                auto storage = std::make_unique<ComponentStorage<T>>();
                // Transfer ownership to the registry
                it = m_Storages.emplace(key, std::move(storage)).first;
            }

            return static_cast<ComponentStorage<T>&>(*it->second);
        }

        struct EntitySlot
        {
            std::uint32_t Generation = 0;
            bool Alive = false;
        };
    private:
        std::vector<EntitySlot> m_Slots{EntitySlot{}};
        std::vector<std::uint32_t> m_FreeIndices;

        std::unordered_map<
            std::type_index,
            std::unique_ptr<IComponentStorage>
        > m_Storages;

    };
}
