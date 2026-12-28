#include "ECS/BenchmarkCases.h"
#include "ECS/BenchmarkComponents.h"
#include "ECS/BenchmarkUtilities.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <string_view>
#include <unordered_map>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"
#include "ECS/Storage/ComponentStorage.h"

namespace Benchmarks::ECS
{
    using namespace Core::ECS;

    namespace
    {
        void PrintStorageMemory(
            std::string_view stage,
            const ComponentStorage<BenchPosition>& storage)
        {
            const auto memory = storage.GetMemoryUsage();

            std::cout
                << "stage=" << stage
                << ", components=" << memory.ComponentCount
                << ", sparse_size=" << memory.SparseSize
                << ", sparse_capacity=" << memory.SparseCapacity
                << ", entity_capacity=" << memory.EntityCapacity
                << ", component_capacity=" << memory.ComponentCapacity
                << ", used_bytes=" << memory.UsedBytes
                << ", reserved_bytes=" << memory.ReservedBytes
                << ", unused_bytes=" << memory.GetUnusedBytes()
                << ", utilization_percent="
                << memory.GetUtilization() * 100.0
                << '\n';
        }

        template<typename SparseFunction, typename MapFunction>
        void MeasurePair(
            std::size_t sample,
            Timings& sparseTimes,
            Timings& mapTimes,
            SparseFunction&& sparseFunction,
            MapFunction&& mapFunction)
        {
            auto runSparse = [&]
            {
                if (sample < WarmupCount)
                    sparseFunction();
                else
                    sparseTimes.Record(sparseFunction);
            };

            auto runMap = [&]
            {
                if (sample < WarmupCount)
                    mapFunction();
                else
                    mapTimes.Record(mapFunction);
            };

            if (sample % 2 == 0)
            {
                runSparse();
                runMap();
            }
            else
            {
                runMap();
                runSparse();
            }
        }
    }

    void RunReuseCase(std::size_t count)
    {
        ComponentStorage<BenchPosition> storage;

        std::vector<Entity> insertionOrder;
        insertionOrder.reserve(count);

        for (std::size_t i = 0; i < count; ++i)
        {
            insertionOrder.push_back({
                static_cast<std::uint32_t>(i + 1),
                1
            });
        }

        std::mt19937 random{42};

        std::shuffle(
            insertionOrder.begin(),
            insertionOrder.end(),
            random);

        auto removalOrder = insertionOrder;

        std::shuffle(
            removalOrder.begin(),
            removalOrder.end(),
            random);

        std::cout << "reuse_entities=" << count << '\n';
        PrintStorageMemory("empty", storage);

        for (const Entity entity : insertionOrder)
        {
            Require(
                storage.Add(
                    entity,
                    BenchPosition{entity.Index}) != nullptr,
                "initial storage fill");
        }

        PrintStorageMemory("filled", storage);

        const auto baseline = storage.GetMemoryUsage();

        auto checkCapacity = [&]
        {
            const auto memory = storage.GetMemoryUsage();

            Require(
                memory.SparseSize == baseline.SparseSize &&
                memory.SparseCapacity == baseline.SparseCapacity &&
                memory.EntityCapacity == baseline.EntityCapacity &&
                memory.ComponentCapacity == baseline.ComponentCapacity,
                "capacity stable during reuse");
        };

        Timings removeTimes;
        Timings refillTimes;

        std::uint64_t checksum = 0;

        for (std::size_t sample = 0;
            sample < WarmupCount + SampleCount;
            ++sample)
        {
            std::size_t removed = 0;

            auto remove = [&]
            {
                for (const Entity entity : removalOrder)
                    removed += storage.Remove(entity);
            };

            if (sample < WarmupCount)
                remove();
            else
                removeTimes.Record(remove);

            Require(
                removed == count && storage.Size() == 0,
                "storage emptied");

            checkCapacity();

            for (const Entity entity : insertionOrder)
            {
                Require(
                    storage.Get(entity) == nullptr,
                    "removed component absent");
            }

            if (sample == 0)
                PrintStorageMemory("emptied", storage);

            std::size_t added = 0;

            auto refill = [&]
            {
                for (const Entity entity : insertionOrder)
                {
                    added += storage.Add(
                        entity,
                        BenchPosition{entity.Index}) != nullptr;
                }
            };

            if (sample < WarmupCount)
                refill();
            else
                refillTimes.Record(refill);

            Require(
                added == count && storage.Size() == count,
                "storage refilled");

            checkCapacity();

            for (const Entity entity : insertionOrder)
            {
                const auto* position = storage.Get(entity);

                Require(
                    position && position->X == entity.Index,
                    "refilled component value");

                checksum += position->X;
            }

            if (sample == 0)
                PrintStorageMemory("refilled", storage);
        }

        removeTimes.Print("remove_all_direct_sparse");
        refillTimes.Print("refill_direct_sparse");

        std::cout << "reuse_checksum=" << checksum << '\n';
    }

    void RunRareComponentMemoryCase()
    {
        ComponentStorage<BenchPosition> storage;

        Require(
            storage.Add(
                Entity{1000000, 1},
                BenchPosition{7}) != nullptr,
            "rare component insertion");

        PrintStorageMemory(
            "one_high_index_component",
            storage);
    }

    void RunOperationCase(std::size_t count)
    {
        Timings sparseInsert, mapInsert;
        Timings sparseHit, mapHit;
        Timings sparseRemove, mapRemove;
        Timings sparseMixed, mapMixed;

        std::uint64_t checksum = 0;

        for (std::size_t sample = 0;
            sample < WarmupCount + SampleCount;
            ++sample)
        {
            Registry registry;

            std::unordered_map<
                Entity,
                BenchPosition,
                EntityHash
            > positions;

            std::vector<Entity> entities;
            entities.reserve(count);

            // Entity creation is outside the insertion measurement.
            for (std::size_t i = 0; i < count; ++i)
                entities.push_back(registry.CreateEntity());

            std::mt19937 random{42};

            std::shuffle(
                entities.begin(),
                entities.end(),
                random);

            std::uint64_t expectedAll = 0;

            for (const Entity entity : entities)
                expectedAll += entity.Index;

            std::size_t sparseAdded = 0;
            std::size_t mapAdded = 0;

            MeasurePair(
                sample,
                sparseInsert,
                mapInsert,
                [&]
                {
                    for (const Entity entity : entities)
                    {
                        sparseAdded +=
                            registry.AddComponent(
                                entity,
                                BenchPosition{entity.Index}) != nullptr;
                    }
                },
                [&]
                {
                    for (const Entity entity : entities)
                    {
                        mapAdded += positions.emplace(
                            entity,
                            BenchPosition{entity.Index}).second;
                    }
                });

            Require(
                sparseAdded == count && mapAdded == count,
                "insertion count");

            // Query in a different order from insertion.
            std::shuffle(
                entities.begin(),
                entities.end(),
                random);

            auto lookupSparse = [&]
            {
                std::uint64_t sum = 0;

                for (const Entity entity : entities)
                {
                    if (const auto* position =
                            registry.GetComponent<BenchPosition>(entity))
                    {
                        sum += position->X;
                    }
                }

                return sum;
            };

            auto lookupMap = [&]
            {
                std::uint64_t sum = 0;

                for (const Entity entity : entities)
                {
                    auto it = positions.find(entity);

                    if (it != positions.end())
                        sum += it->second.X;
                }

                return sum;
            };

            std::uint64_t sparseSum = 0;
            std::uint64_t mapSum = 0;

            MeasurePair(
                sample,
                sparseHit,
                mapHit,
                [&] { sparseSum = lookupSparse(); },
                [&] { mapSum = lookupMap(); });

            Require(
                sparseSum == expectedAll &&
                    mapSum == expectedAll,
                "successful lookup checksum");

            const std::size_t removeCount = count / 2;

            std::size_t sparseRemoved = 0;
            std::size_t mapRemoved = 0;

            MeasurePair(
                sample,
                sparseRemove,
                mapRemove,
                [&]
                {
                    for (std::size_t i = 0; i < removeCount; ++i)
                    {
                        sparseRemoved +=
                            registry.RemoveComponent<BenchPosition>(
                                entities[i]);
                    }
                },
                [&]
                {
                    for (std::size_t i = 0; i < removeCount; ++i)
                        mapRemoved += positions.erase(entities[i]);
                });

            Require(
                sparseRemoved == removeCount &&
                    mapRemoved == removeCount,
                "removal count");

            std::uint64_t expectedRemaining = 0;

            for (std::size_t i = removeCount; i < count; ++i)
                expectedRemaining += entities[i].Index;

            // Mix successful and unsuccessful lookups.
            auto mixedOrder = entities;

            std::shuffle(
                mixedOrder.begin(),
                mixedOrder.end(),
                random);

            entities.swap(mixedOrder);

            MeasurePair(
                sample,
                sparseMixed,
                mapMixed,
                [&] { sparseSum = lookupSparse(); },
                [&] { mapSum = lookupMap(); });

            Require(
                sparseSum == expectedRemaining &&
                    mapSum == expectedRemaining,
                "mixed lookup checksum");

            // mixedOrder now holds the earlier removal ordering.
            for (std::size_t i = 0; i < count; ++i)
            {
                const Entity entity = mixedOrder[i];
                const bool expected = i >= removeCount;

                const auto* position =
                    registry.GetComponent<BenchPosition>(entity);

                const auto it = positions.find(entity);

                Require(
                    (position != nullptr) == expected,
                    "sparse membership");

                Require(
                    (it != positions.end()) == expected,
                    "map membership");

                if (expected)
                {
                    Require(
                        position->X == entity.Index,
                        "sparse value");

                    Require(
                        it->second.X == entity.Index,
                        "map value");
                }
            }

            checksum += sparseSum + mapSum;
        }

        std::cout
            << "operation_entities=" << count
            << ", checksum=" << checksum
            << '\n';

        sparseInsert.Print("insert_fresh_sparse");
        mapInsert.Print("insert_fresh_map");

        sparseHit.Print("lookup_hit_sparse");
        mapHit.Print("lookup_hit_map");

        sparseRemove.Print("remove_half_sparse");
        mapRemove.Print("remove_half_map");

        sparseMixed.Print("lookup_half_missing_sparse");
        mapMixed.Print("lookup_half_missing_map");
    }
}
