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
        ComponentStorage<T>& GetOrCreateStorage()
        {
            // Ensures T is not const or &
            static_assert(std::is_same_v<T, std::remove_cvref_t<T>>,
                "Use a plain component type.");

            const std::type_index key{typeid(T)};

            auto it = m_Storages.find(key);

            if (it == m_Storages.end())
            {
                auto storage = std::make_unique<ComponentStorage<T>>();
                // transfer ownersgip of unique ptr to storage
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
