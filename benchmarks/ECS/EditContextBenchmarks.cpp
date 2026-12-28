#include "ECS/BenchmarkCases.h"
#include "ECS/BenchmarkComponents.h"
#include "ECS/BenchmarkUtilities.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Editing/EditContext.h"
#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Benchmarks::ECS
{
    using namespace Core::ECS;

    void RunEditCase(std::size_t count, bool preallocate)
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
