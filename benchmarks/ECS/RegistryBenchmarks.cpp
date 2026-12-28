#include "ECS/BenchmarkCases.h"
#include "ECS/BenchmarkComponents.h"
#include "ECS/BenchmarkUtilities.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <unordered_map>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"
#include "ECS/Storage/ComponentStorage.h"

namespace Benchmarks::ECS
{
    using namespace Core::ECS;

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
}
