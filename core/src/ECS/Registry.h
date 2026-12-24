#pragma once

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
            if (m_Slots.size() > (std::numeric_limits<Entity>::max)())
                return 0;

            const Entity entity = static_cast<Entity>(m_Slots.size());
            m_Slots.push_back(EntitySlot{true});

            return entity;
        }
        bool IsAlive(Entity entity) const
        {
            return entity != 0 && entity < m_Slots.size() && m_Slots[entity].Alive;
        }
        bool DestroyEntity(Entity entity)
        {
            if (!IsAlive(entity))
                return false;

            m_Slots[entity].Alive = false;
            for (auto& [key, storage] : m_Storages)
                storage->Remove(entity);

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
    private:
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

        struct EntitySlot { bool Alive = false; };
    private:
        std::vector<EntitySlot> m_Slots{EntitySlot{}};

        std::unordered_map<
            std::type_index,
            std::unique_ptr<IComponentStorage>
        > m_Storages;

    };
}
