#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Storage/IComponentStorage.h"

namespace Core::ECS
{
    template<typename T>
    class ComponentStorage : public IComponentStorage
    {
        using Index = std::uint32_t;
        static constexpr Index InvalidIndex = (std::numeric_limits<Index>::max)();
        static_assert(!std::is_same_v<T,bool>, "Wrap bool in a component struct.");
        static_assert(std::is_nothrow_move_constructible_v<T>);
        static_assert(std::is_nothrow_move_assignable_v<T>);
    public:
        T* Add(Entity entity, const T& component) { return Emplace(entity, component); }

        template<typename... Args>
        T* Emplace(Entity entity, Args&&... args)
        {
            if (entity.Index == 0 || entity.Generation == 0)
                return nullptr;

            const std::size_t index = entity.Index;

            // Validate storage capacity
            if (index >= m_Sparse.max_size() || m_DenseEntities.size() >= InvalidIndex)
                return nullptr;

            // Grow Sparse array
            if (index >= m_Sparse.size())
                m_Sparse.resize(index + 1, InvalidIndex);

            // Prevent Duplicates
            if (m_Sparse[index] != InvalidIndex)
                return nullptr;

            const auto dense = static_cast<Index>(m_DenseEntities.size());
            m_DenseEntities.push_back(entity);

            // Try to add component, else undo
            try
            {
                m_DenseComponents.emplace_back(std::forward<Args>(args)...);
            }
            catch(...)
            {
                m_DenseEntities.pop_back();
                throw;
            }

            m_Sparse[index] = dense;

            return std::addressof(m_DenseComponents.back());
        }

        bool Remove(Entity entity) override
        {
            //Swap and Pop removal
            const Index dense = FindDenseIndex(entity);

            if (dense == InvalidIndex)
                return false;

            const auto last = m_DenseEntities.size() - 1;

            if (dense != last)
            {
                const Entity moved = m_DenseEntities[last];

                //Move Last to DenseIdx
                m_DenseComponents[dense] = std::move(m_DenseComponents[last]);

                m_DenseEntities[dense] = moved;

                m_Sparse[moved.Index] = dense;
            }

            m_DenseComponents.pop_back();
            m_DenseEntities.pop_back();
            m_Sparse[entity.Index] = InvalidIndex;

            return true;
        }

        [[nodiscard]]
        auto Get(this auto& self, Entity entity) noexcept
        {
            const Index dense = self.FindDenseIndex(entity);
            return dense == InvalidIndex ? nullptr : std::addressof(self.m_DenseComponents[dense]);
        }

        [[nodiscard]]
        bool Has(Entity entity) const noexcept
        {
            return FindDenseIndex(entity) != InvalidIndex;
        }

        [[nodiscard]]
        std::size_t Size() const noexcept
        {
            return m_DenseComponents.size();
        }

        [[nodiscard]]
        StorageMemoryUsage GetMemoryUsage() const noexcept override
        {
            StorageMemoryUsage usage{};

            usage.ComponentCount = m_DenseComponents.size();

            usage.SparseSize = m_Sparse.size();
            usage.SparseCapacity = m_Sparse.capacity();

            usage.EntityCapacity = m_DenseEntities.capacity();
            usage.ComponentCapacity = m_DenseComponents.capacity();

            usage.UsedBytes =
                m_Sparse.size() * sizeof(Index) +
                m_DenseEntities.size() * sizeof(Entity) +
                m_DenseComponents.size() * sizeof(T);

            usage.ReservedBytes =
                m_Sparse.capacity() * sizeof(Index) +
                m_DenseEntities.capacity() * sizeof(Entity) +
                m_DenseComponents.capacity() * sizeof(T);

            return usage;
        }

        template<typename Func>
        void ForEach(this auto& self, Func&& callback)
        {
            const auto count = self.m_DenseComponents.size();
            for(std::size_t i = 0; i < count; i++)
            {
                const Entity entity = self.m_DenseEntities[i];
                callback(entity, self.m_DenseComponents[i]);
            }
        }
    private:
        Index FindDenseIndex(Entity entity) const noexcept
        {
            if (entity.Index >= m_Sparse.size())
                return InvalidIndex;

            const Index dense = m_Sparse[entity.Index];

            if (dense >= m_DenseEntities.size() || m_DenseEntities[dense] != entity)
                return InvalidIndex;

            return dense;
        }
    private:
        std::vector<Index> m_Sparse;
        std::vector<Entity> m_DenseEntities;
        std::vector<T> m_DenseComponents;
    };
}
