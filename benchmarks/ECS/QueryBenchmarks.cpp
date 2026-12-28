#include "ECS/BenchmarkCases.h"
#include "ECS/BenchmarkComponents.h"
#include "ECS/BenchmarkUtilities.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <random>
#include <unordered_map>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Benchmarks::ECS
{
    using namespace Core::ECS;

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
}
