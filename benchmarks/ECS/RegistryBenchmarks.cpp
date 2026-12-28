#include "ECS/Registry.h"
#include "ECS/Storage/ComponentStorage.h"
#include "ECS/Editing/EditContext.h"
#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Entity.h"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace
{
    using namespace Core::ECS;

    struct BenchPosition
    {
        std::uint64_t X = 0;
    };

    struct BenchVelocity
    {
        std::uint64_t X = 1;
    };

    constexpr std::size_t WarmupCount = 10;
    constexpr std::size_t SampleCount = 100;

    void Require(bool condition, std::string_view message)
    {
        if (!condition)
        {
            std::cerr
                << "Benchmark validation failed - "
                << message << '\n';

            std::exit(EXIT_FAILURE);
        }
    }

    struct Timings
    {
        std::vector<double> Samples;

        Timings()
        {
            Samples.reserve(SampleCount);
        }

        template<typename Function>
        void Record(Function&& function)
        {
            const auto start =
                std::chrono::steady_clock::now();

            function();

            const auto end =
                std::chrono::steady_clock::now();

            Samples.push_back(
                std::chrono::duration<double, std::micro>(
                    end - start).count());
        }

        void Print(std::string_view name)
        {
            std::sort(Samples.begin(), Samples.end());

            const double median =
                (Samples[49] + Samples[50]) / 2.0;

            const double p95 = Samples[94];

            std::cout
                << name
                << ", median_us=" << median
                << ", p95_us=" << p95
                << '\n';
        }
    };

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

    void RunCase(std::size_t count, std::size_t percent)
    {
        Registry registry;

        std::unordered_map<Entity, BenchPosition, EntityHash>
            positions;

        std::unordered_map<Entity, BenchVelocity, EntityHash>
            velocities;

        std::vector<Entity> entities;
        entities.reserve(count);

        const std::size_t movingCount =
            count * percent / 100;

        positions.reserve(count);
        velocities.reserve(movingCount);

        for (std::size_t i = 0; i < count; ++i)
        {
            const Entity entity = registry.CreateEntity();
            entities.push_back(entity);

            const BenchPosition position{
                static_cast<std::uint64_t>(i)
            };

            Require(
                registry.AddComponent(entity, position) != nullptr,
                "position insertion");

            positions.emplace(entity, position);
        }

        std::vector<std::size_t> order(count);

        std::iota(
            order.begin(),
            order.end(),
            std::size_t{0});

        std::mt19937 random{42};
        std::shuffle(order.begin(), order.end(), random);

        for (std::size_t i = 0; i < movingCount; ++i)
        {
            const Entity entity = entities[order[i]];

            Require(
                registry.AddComponent(
                    entity, BenchVelocity{}) != nullptr,
                "velocity insertion");

            velocities.emplace(entity, BenchVelocity{});
        }

        auto updateSparse = [&]
        {
            registry.ForEach<
                BenchPosition,
                const BenchVelocity>(
                [](Entity,
                   BenchPosition& position,
                   const BenchVelocity& velocity)
                {
                    position.X += velocity.X;
                });
        };

        // Velocity is always the smaller pool or tied for smallest.
        auto updateMap = [&]
        {
            for (const auto& [entity, velocity] : velocities)
            {
                auto it = positions.find(entity);

                if (it != positions.end())
                    it->second.X += velocity.X;
            }
        };

        for (std::size_t i = 0; i < WarmupCount; ++i)
        {
            updateSparse();
            updateMap();
        }

        Timings sparseTimes;
        Timings mapTimes;

        for (std::size_t i = 0; i < SampleCount; ++i)
        {
            // Alternate execution order to reduce ordering bias.
            if (i % 2 == 0)
            {
                sparseTimes.Record(updateSparse);
                mapTimes.Record(updateMap);
            }
            else
            {
                mapTimes.Record(updateMap);
                sparseTimes.Record(updateSparse);
            }
        }

        std::size_t matches = 0;

        registry.ForEach<
            const BenchPosition,
            const BenchVelocity>(
            [&](Entity,
                const BenchPosition&,
                const BenchVelocity&)
            {
                ++matches;
            });

        Require(matches == movingCount, "query match count");

        std::uint64_t checksum = 0;

        for (std::size_t i = 0; i < count; ++i)
        {
            const Entity entity = entities[i];

            const auto* position =
                registry.GetComponent<BenchPosition>(entity);

            const bool moving = velocities.contains(entity);

            const auto expected =
                static_cast<std::uint64_t>(i) +
                (moving ? WarmupCount + SampleCount : 0);

            Require(
                position && position->X == expected,
                "sparse result");

            Require(
                positions.at(entity).X == expected,
                "map result");

            Require(
                registry.HasComponent<BenchVelocity>(entity)
                    == moving,
                "component membership");

            checksum += position->X;
        }

        std::cout
            << "entities=" << count
            << ", velocity_percent=" << percent
            << ", matches=" << matches
            << ", checksum=" << checksum
            << '\n';

        sparseTimes.Print("sparse");
        mapTimes.Print("unordered_map");
    }

    void RunEditCase(std::size_t count, bool preallocate = false)
    {
        Timings record;
        Timings pending;
        Timings playback;
        Timings first;
        Timings repeat;
        Timings raw;
        Timings has;
        Timings cachedHandle;
        Timings preparation;

        for (std::size_t i = 0;
            i < WarmupCount + SampleCount;
            ++i)
        {
            Registry registry;
            EditContext edits{registry};

            std::vector<Entity> order;

            std::uint64_t expected = 0;

            for (std::size_t j = 0; j < count; ++j)
            {
                const Entity entity = registry.CreateEntity();

                order.push_back(entity);

                expected += entity.Index;
            }

            std::mt19937 random{42};

            std::shuffle(
                order.begin(),
                order.end(),
                random);

            auto measure = [&](Timings& times, auto function)
            {
                if (i < WarmupCount)
                    function();
                else
                    times.Record(function);
            };

            if (preallocate)
            {
                measure(
                    preparation,
                    [&]
                    {
                        Require(
                            edits.Reserve(count, count, 0),
                            "Edit capacity reserved");
                    });
            }
            // Record deferred component additions.
            measure(
                record,
                [&]
                {
                    for (Entity entity : order)
                    {
                        edits.AddComponent(
                            entity,
                            BenchPosition{entity.Index});
                    }
                });

            Require(
                edits.PendingCount() == count,
                "queued additions");

            // Shared lookup and validation logic.
            auto scan = [&](Timings& times, auto get)
            {
                std::uint64_t sum = 0;

                measure(
                    times,
                    [&]
                    {
                        for (Entity entity : order)
                        {
                            if (const auto* position = get(entity))
                                sum += position->X;
                        }
                    });

                Require(
                    sum == expected,
                    "edit lookup checksum");
            };

            auto readEdit = [&](Entity entity)
            {
                return edits.GetComponent<BenchPosition>(
                    entity).Get();
            };

            auto readRegistry = [&](Entity entity)
            {
                return registry.GetComponent<BenchPosition>(
                    entity);
            };

            // Change lookup order from insertion order.
            std::shuffle(
                order.begin(),
                order.end(),
                random);

            // Retrieve pending components.
            scan(pending, readEdit);

            Require(
                !readRegistry(order.front()),
                "still deferred");

            // Commit pending changes.
            std::size_t applied = 0;

            measure(
                playback,
                [&]
                {
                    applied = edits.Playback();
                });

            Require(
                applied == count &&
                edits.PendingCount() == 0,
                "playback completed");

            // Fresh context for committed component access.
            EditContext reads{registry};

            auto readCommitted = [&](Entity entity)
            {
                return reads.GetComponent<BenchPosition>(
                    entity).Get();
            };

            if (i % 2 == 0)
                scan(raw, readRegistry);

            // First lookup creates edit entries.
            scan(first, readCommitted);

            // Second lookup reuses those entries.
            scan(repeat, readCommitted);

            if (i % 2 != 0)
                scan(raw, readRegistry);

            std::vector<ComponentHandle<BenchPosition>> handles;
            handles.reserve(order.size());

            // Acquire handles outside the measured section.
            for (Entity entity : order)
            {
                handles.push_back(
                    reads.GetComponent<BenchPosition>(entity));
            }

            std::uint64_t handleSum = 0;

            measure(
                cachedHandle,
                [&]
                {
                    for (const auto& handle : handles)
                    {
                        if (const auto* position = handle.Get())
                            handleSum += position->X;
                    }
                });

            Require(
                handleSum == expected,
                "Cached handle checksum");

            // Independent context for presence checks.
            EditContext presence{registry};

            std::size_t hits = 0;

            measure(
                has,
                [&]
                {
                    for (Entity entity : order)
                    {
                        hits += presence.HasComponent<
                            BenchPosition>(entity);
                    }
                });

            Require(
                hits == count,
                "presence count");
        }

        std::cout
            << "edit_entities=" << count
            << ", reserved=" << preallocate
            << '\n';

        if (preallocate)
            preparation.Print("edit_reserve");

        record.Print("edit_record_add");
        pending.Print("edit_get_pending");
        playback.Print("edit_playback");

        raw.Print("registry_get");

        first.Print("edit_get_first");
        repeat.Print("edit_get_repeat");

        has.Print("edit_has_first");
        cachedHandle.Print("edit_cached_handle_get");
    }

    void RunLookupCase(
    std::size_t count,
    std::size_t stride)
    {
        Registry registry;
        ComponentStorage<BenchPosition> storage;

        std::unordered_map<
            Entity,
            BenchPosition,
            EntityHash
        > map;

        std::vector<Entity> order;

        std::uint64_t expected = 0;

        for (std::size_t i = 0; i < count; ++i)
        {
            const Entity entity = registry.CreateEntity();

            order.push_back(entity);

            if (i % stride != 0)
                continue;

            const BenchPosition position{entity.Index};

            Require(
                storage.Add(entity, position) != nullptr,
                "direct insert");

            Require(
                registry.AddComponent(entity, position) != nullptr,
                "registry insert");

            Require(
                map.emplace(entity, position).second,
                "map insert");

            expected += position.X;
        }

        Timings direct;
        Timings viaRegistry;
        Timings viaMap;

        std::mt19937 random{42};

        for (std::size_t i = 0;
            i < WarmupCount + SampleCount;
            ++i)
        {
            std::shuffle(
                order.begin(),
                order.end(),
                random);

            auto measure = [&](Timings& times, auto get)
            {
                std::uint64_t sum = 0;

                auto scan = [&]
                {
                    for (Entity entity : order)
                    {
                        if (const auto* position = get(entity))
                            sum += position->X;
                    }
                };

                if (i < WarmupCount)
                    scan();
                else
                    times.Record(scan);

                Require(
                    sum == expected,
                    "lookup checksum");
            };

            for (int slot = 0; slot < 3; ++slot)
            {
                switch ((i + slot) % 3)
                {
                    case 0:
                        measure(
                            direct,
                            [&](Entity entity)
                            {
                                return storage.Get(entity);
                            });
                        break;

                    case 1:
                        measure(
                            viaRegistry,
                            [&](Entity entity)
                            {
                                return registry.GetComponent<
                                    BenchPosition>(entity);
                            });
                        break;

                    case 2:
                        measure(
                            viaMap,
                            [&](Entity entity)
                            {
                                auto it = map.find(entity);

                                return it == map.end()
                                    ? nullptr
                                    : &it->second;
                            });
                        break;
                }
            }
        }

        std::cout
            << "lookup_count=" << count
            << ", hits=" << map.size()
            << ", checksum=" << expected
            << '\n';

        direct.Print("direct_storage");
        viaRegistry.Print("registry");
        viaMap.Print("map");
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

    void RunBulkEditDestroyCase(std::size_t count)
    {
        Timings timings;

        for (std::size_t sample = 0;
            sample < WarmupCount + SampleCount;
            ++sample)
        {
            Registry registry;
            EditContext edits{registry};

            std::vector<Entity> entities;
            entities.reserve(count);

            for (std::size_t i = 0; i < count; ++i)
            {
                const Entity entity = registry.CreateEntity();
                entities.push_back(entity);

                Require(
                    registry.EmplaceComponent<BenchPosition>(entity)
                        != nullptr,
                    "Benchmark component added");

                Require(
                    edits.GetComponent<BenchPosition>(entity).IsValid(),
                    "Benchmark entry tracked");
            }

            auto destroy = [&]
            {
                for (Entity entity : entities)
                {
                    Require(
                        edits.DestroyEntity(entity),
                        "Destruction recorded");
                }
            };

            if (sample < WarmupCount)
                destroy();
            else
                timings.Record(destroy);

            Require(
                edits.Playback() == count,
                "All destruction commands applied");

            for (Entity entity : entities)
            {
                Require(
                    !registry.IsAlive(entity),
                    "Entity destroyed");
            }
        }

        std::cout
            << "bulk_edit_destroy_entities=" << count
            << '\n';

        timings.Print("edit_record_bulk_destroy");
    }
}

int main(int argc, char** argv)
{
    if (argc == 2 && std::string_view{argv[1]} == "--build-info")
    {
#if defined(JGE_ECS_BENCHMARK_RELEASE) && defined(NDEBUG)
        std::cout << "JGE_ECS_BENCHMARK_RELEASE=1\n";
        return EXIT_SUCCESS;
#else
        std::cout << "JGE_ECS_BENCHMARK_RELEASE=0\n";
        return EXIT_FAILURE;
#endif
    }

#ifdef NDEBUG
    std::cout
        << "Assertions disabled. Confirm Release optimization "
           "in the build log.\n";
#else
    std::cout
        << "Assertions enabled. Use this build for validation.\n";
#endif

    std::cout << std::fixed << std::setprecision(3);
    std::cout << std::unitbuf;

    for (const std::size_t count : {1000u, 10000u, 100000u})
    {
        for (const std::size_t percent : {1u, 10u, 100u})
            RunCase(count, percent);

        RunOperationCase(count);
        RunReuseCase(count);

        RunLookupCase(count, 1);
        RunLookupCase(count, 2);
    }

    RunRareComponentMemoryCase();

    for (const std::size_t count : {100u, 1000u, 10000u})
    {
        RunEditCase(count, false);
        RunEditCase(count, true);
    }

    for (const std::size_t count : {1000u, 4000u, 8000u})
    {
        RunBulkEditDestroyCase(count);
    }
}
