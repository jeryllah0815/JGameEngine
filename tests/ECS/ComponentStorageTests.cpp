#include <cstddef>
#include <cstdint>
#include <type_traits>

#include "ECS/Entity.h"
#include "ECS/Fixtures/Position.h"
#include "ECS/Storage/ComponentStorage.h"
#include "ECS/Storage/IComponentStorage.h"
#include "ECS/TestSuites.h"
#include "ECS/TestUtilities.h"

namespace Tests::ECS
{
    namespace
    {
        using namespace Core::ECS;
        using Fixtures::Position;

    void CheckStorage()
    {
        ComponentStorage<Position> storage;
        const auto& view = storage;
        constexpr Entity horse{1, 1};

        static_assert(std::is_same_v<decltype(storage.Get(horse)), Position*>);
        static_assert(std::is_same_v<decltype(view.Get(horse)), const Position*>);

        auto* saved = storage.Add(horse, {10.0f, 20.0f});
        Check(saved && saved == view.Get(horse), "Add returns the stored component");
        Check(storage.Add(horse, {99.0f, 99.0f}) == nullptr, "Duplicate Add fails");
        Check(storage.Get(horse)->X == 10.0f, "Duplicate Add preserves the original");
        IComponentStorage& base = storage;
        Check(base.Remove(horse), "Removal through the base interface");
        Check(view.Get(horse) == nullptr, "Removal clears the component");
    }

    void CheckStorageRemovalAndReuse()
    {
        ComponentStorage<Position> storage;

        constexpr Entity horse{2, 1};
        constexpr Entity wolf{7, 1};
        constexpr Entity tree{4, 1};
        constexpr Entity dragon{7, 2};

        Check(storage.Add(horse, {10.0f, 0.0f}),
            "Add horse");

        Check(storage.Add(wolf, {20.0f, 0.0f}),
            "Add wolf");

        Check(storage.Add(tree, {30.0f, 0.0f}),
            "Add tree");

        Check(!storage.Has({3, 1}),
            "Gap has no position");

        Check(storage.Remove(wolf),
            "Remove middle entry");

        Check(!storage.Has(wolf),
            "Wolf is gone");

        const auto* moved = storage.Get(tree);

        Check(moved && moved->X == 30.0f,
            "Tree kept its position");

        Check(storage.Add(dragon, {40.0f, 0.0f}),
            "Reuse index 7");

        Check(!storage.Get(wolf),
            "Reject stale read");

        Check(!storage.Remove(wolf),
            "Reject stale removal");

        const auto* current = storage.Get(dragon);

        Check(current && current->X == 40.0f,
            "Dragon survived");

        Check(storage.Remove(dragon),
            "Remove last entry");
    }


    void CheckStorageMemoryUsage()
    {
        ComponentStorage<Position> storage;

        const Entity horse{1, 1};
        const Entity tree{2, 1};

        const auto empty = storage.GetMemoryUsage();

        Check(empty.ComponentCount == 0,
            "Initially empty");

        Check(empty.UsedBytes == 0,
            "Initially no used bytes");

        storage.Add(horse, Position{10.0f, 20.0f});
        storage.Add(tree, Position{30.0f, 40.0f});

        const auto filled = storage.GetMemoryUsage();

        Check(filled.ComponentCount == 2,
            "Two stored components");

        Check(filled.SparseSize == 3,
            "Sparse index includes reserved index zero");

        const std::size_t expectedBytes =
            3 * sizeof(std::uint32_t) +
            2 * sizeof(Entity) +
            2 * sizeof(Position);

        Check(filled.UsedBytes == expectedBytes,
            "Correct used memory");

        Check(filled.ReservedBytes >= filled.UsedBytes,
            "Capacity covers used memory");

        storage.Remove(horse);
        storage.Remove(tree);

        const auto removed = storage.GetMemoryUsage();

        Check(removed.ComponentCount == 0,
            "All components removed");

        Check(removed.SparseSize == filled.SparseSize,
            "Sparse index retained");

        Check(removed.ReservedBytes == filled.ReservedBytes,
            "Allocated capacity retained");

        Check(
            removed.UsedBytes == 3 * sizeof(std::uint32_t),
            "Only sparse indices remain");

        storage.Add(horse, Position{50.0f, 60.0f});

        const auto refilled = storage.GetMemoryUsage();

        Check(refilled.ReservedBytes == filled.ReservedBytes,
            "Existing capacity reused");
    }

    }

    void RunComponentStorageTests()
    {
        CheckStorage();
        CheckStorageRemovalAndReuse();
        CheckStorageMemoryUsage();
    }
}
