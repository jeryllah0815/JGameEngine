#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <type_traits>
#include <tuple>
#include <utility>
#include <vector>

#include "ECS/ComponentType.h"
#include "ECS/Utility/OperationGuard.h"
#include "ECS/Entity.h"
#include "ECS/Storage/ComponentStorage.h"
#include "ECS/Storage/IComponentStorage.h"

namespace Core::ECS
{
    // Owns entity lifetime and committed component storage.
    // Structural changes are rejected during iteration and mutation.
    //
    // Component pointers and references are borrowed and can be invalidated
    // by structural changes, including storage growth and swap-pop removal.
    class Registry
    {
    public:
        Registry() = default;
        ~Registry()
        {
            m_IsMutating = true;
            m_Storages.clear();
        }
        Entity CreateEntity()
        {
            if (!CanModifyStructure())
                return {};

            Utility::OperationGuard guard{m_IsMutating};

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
        [[nodiscard]]
        bool IsAlive(Entity entity) const noexcept
        {
            if (entity.Index == 0 || entity.Index >= m_Slots.size())
                return false;

            const auto& slot = m_Slots[entity.Index];

            return slot.Alive && slot.Generation == entity.Generation;
        }
        bool DestroyEntity(Entity entity)
        {
            if (!CanModifyStructure() || !IsAlive(entity))
                return false;

            Utility::OperationGuard guard{m_IsMutating};

            m_Slots[entity.Index].Alive = false;

            for (auto& storage : m_Storages)
            {
                if (storage)
                    storage->Remove(entity);
            }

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
            if (!CanModifyStructure() || !IsAlive(entity))
                return nullptr;

            Utility::OperationGuard guard{m_IsMutating};

            auto& storage = GetOrCreateStorage<T>();
            return storage.Emplace(entity, std::forward<Args>(args)...);
        }
        template<typename T>
        [[nodiscard]]
        auto GetComponent(this auto& self, Entity entity)
        {
            using Pointer = decltype(self.template FindStorage<T>()->Get(entity));

            if (self.m_IsMutating)
                return Pointer{nullptr};

            auto* storage = self.template FindStorage<T>();
            return storage ? storage->Get(entity) : nullptr;
        }
        template<typename T>
        [[nodiscard]]
        bool HasComponent(Entity entity) const
        {
            if (m_IsMutating)
                return false;

            const auto* storage = FindStorage<T>();
            return storage && storage->Has(entity);
        }
        template<typename T>
        bool RemoveComponent(Entity entity)
        {
            if (!CanModifyStructure())
                return false;

            Utility::OperationGuard guard{m_IsMutating};

            auto* storage = FindStorage<T>();
            return storage ? storage->Remove(entity) : false;
        }

        template<typename... Components, typename Func>
            requires (sizeof...(Components) > 0) //Ensures at least one component type is supplied
        void ForEach(this auto& self, Func&& callback)
        {
            static_assert(IsUniqueTypes<std::remove_const_t<Components>...>(),
                "Each component type may only appear once.");

            if (self.m_IsMutating)
                return;
            IterationGuard guard{self.m_IterationDepth};

            RunQuery(callback, self.template FindQueryStorage<Components>()...);
        }

        [[nodiscard]]
        bool IsIterating() const noexcept { return m_IterationDepth != 0; }
        [[nodiscard]]
        bool CanModifyStructure() const noexcept { return !IsIterating() && !m_IsMutating; }

        Registry(const Registry&) = delete;
        Registry& operator=(const Registry&) = delete;
        Registry(Registry&&) = delete;
        Registry& operator=(Registry&&) = delete;
    private:
        // RAII guard for iteration
        class IterationGuard
        {
        public:
            explicit IterationGuard(std::size_t& depth) noexcept
                : m_Depth(depth) { ++m_Depth; }

            ~IterationGuard() noexcept { --m_Depth; }
            IterationGuard(const IterationGuard&) = delete;
            IterationGuard& operator=(const IterationGuard&) = delete;
        private:
            std::size_t& m_Depth;
        };

        template<typename First, typename ... Others>
        static consteval bool IsUniqueTypes()
        {
            if constexpr (sizeof...(Others) == 0)
            {
                return true;
            }
            else
            {
                return ((!std::is_same_v<First, Others>) && ...) &&
                        IsUniqueTypes<Others...>();
            }
        }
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
        template<typename Func, typename... Stores>
        static void RunQuery(Func& callback, Stores*... stores)
        {
            if ((!stores || ...)) //Checks for missing storage
                return;

            // If single-component, just invoke callback
            if constexpr (sizeof...(Stores) == 1)
            {
                (stores->ForEach(callback), ...);
            }
            else
            {
                const auto smallest = std::min({stores->Size()...});
                if (smallest == 0)
                    return;

                auto tryRun = [&](auto* driver)
                {
                    if (driver->Size() != smallest)
                        return false;

                    IterateFrom(driver, callback, stores...);

                    return true;
                };

                (tryRun(stores) || ...);
            }
        }

        template<typename Driver, typename Func, typename... Stores>
        static void IterateFrom(Driver* driver, Func& callback, Stores*... stores)
        {
            driver->ForEach(
                [&](Entity entity, auto& current)
                {
                    auto resolve = [&](auto* store)
                    {
                        if constexpr (std::is_same_v<decltype(store), Driver*>)
                            return std::addressof(current);
                        else
                            return store->Get(entity);
                    };

                    auto matches = std::tuple{resolve(stores)...};

                    std::apply(
                        [&](auto*... pointers)
                        {
                            if ((pointers && ...))
                                callback(entity, *pointers...);
                        },
                        matches);
                }
            );
        }

        template<typename T, typename Self>
        auto FindStorage(this Self& self)
        {
            using Storage = std::conditional_t<
                std::is_const_v<Self>,
                const ComponentStorage<T>,
                ComponentStorage<T>
            >;

            const auto id = GetComponentTypeID<T>();

            return id < self.m_Storages.size()
                ? static_cast<Storage*>(self.m_Storages[id].get())
                : nullptr;
        }
        template<typename T>
        ComponentStorage<T>& GetOrCreateStorage()
        {
            const auto id = GetComponentTypeID<T>();

            if (id >= m_Storages.size())
                m_Storages.resize(id + 1);

            auto& slot = m_Storages[id];

            if (!slot)
                slot = std::make_unique<ComponentStorage<T>>();

            return static_cast<ComponentStorage<T>&>(*slot);
        }

        struct EntitySlot
        {
            std::uint32_t Generation = 0;
            bool Alive = false;
        };
    private:
        // Handles EntityID assignments and reuse.
        std::vector<EntitySlot> m_Slots{EntitySlot{}};
        std::vector<std::uint32_t> m_FreeIndices;

        // Stores vector of component storages
        std::vector<std::unique_ptr<IComponentStorage>> m_Storages;

        mutable std::size_t m_IterationDepth = 0;
        bool m_IsMutating = false;
    };
}
