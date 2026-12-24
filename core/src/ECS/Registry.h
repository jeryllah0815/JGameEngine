#pragma once

#include "ECS/ComponentStorage.h"
#include "ECS/Entity.h"
#include "ECS/IComponentStorage.h"

#include <memory>
#include <type_traits>
#include <typeindex>
#include <unordered_map>
#include <utility>

namespace Core::ECS
{
    class Registry
    {
    public:
        Entity CreateEntity()
        {
            return m_NextEntity++;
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
            if (entity == 0 || entity >= m_NextEntity)
                return nullptr;

            auto& storage = GetOrCreateStorage<T>();
            return storage.Emplace(entity, std::forward<Args>(args)...);
        }
        template<typename T>
        T* GetComponent(Entity entity)
        {
            auto* storage = FindStorage<T>();
            return storage ? storage->Get(entity) : nullptr;
        }
        template<typename T>
        const T* GetComponent(Entity entity) const
        {
            auto* storage = FindStorage<T>();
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
        template<typename T>
        ComponentStorage<T>* FindStorage()
        {
            auto it = m_Storages.find(StorageKey<T>());
            if (it == m_Storages.end())
                return nullptr;

            return static_cast<ComponentStorage<T>*>(it->second.get());
        }
        template<typename T>
        const ComponentStorage<T>* FindStorage() const
        {
            auto it = m_Storages.find(StorageKey<T>());
            if (it == m_Storages.end())
                return nullptr;

            return static_cast<ComponentStorage<T>*>(it->second.get());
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

    private:
        Entity m_NextEntity = 1;

        std::unordered_map<
            std::type_index,
            std::unique_ptr<IComponentStorage>
        > m_Storages;
    };
}
