#include <type_traits>
#include <utility>

#include "ECS/Commands/EntityCommandBuffer.h"
#include "ECS/Editing/EditContext.h"
#include "ECS/Entity.h"
#include "ECS/Fixtures/Position.h"
#include "ECS/Fixtures/TestComponents.h"
#include "ECS/Fixtures/Velocity.h"
#include "ECS/Registry.h"
#include "ECS/TestSuites.h"
#include "ECS/TestUtilities.h"

namespace Tests::ECS
{
    namespace
    {
        using namespace Core::ECS;
        using Fixtures::Position;
        using Fixtures::Velocity;
        using Fixtures::Health;

    void CheckSingleComponentIteration()
    {
        Registry registry;
        const Registry& view = registry;

        int visits = 0;

        registry.ForEach<Position>(
            [&](Entity, Position&)
            {
                ++visits;
            });

        Check(visits == 0,
            "Missing storage is empty");

        const Entity horse = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();
        const Entity tree = registry.CreateEntity();

        Check(registry.AddComponent<Position>(
                horse, {10.0f, 0.0f}),
            "Horse");

        Check(registry.AddComponent<Position>(
                wolf, {20.0f, 0.0f}),
            "Wolf");

        Check(registry.AddComponent<Position>(
                tree, {30.0f, 0.0f}),
            "Tree");

        Check(registry.RemoveComponent<Position>(wolf),
            "Remove middle entry");

        registry.ForEach<Position>(
            [&](Entity entity, Position& position)
            {
                Check(entity == horse || entity == tree,
                    "Only current owners");

                position.X += 5.0f;
                ++visits;
            });

        Check(visits == 2,
            "Visited two positions");

        int horses = 0;
        int trees = 0;

        view.ForEach<Position>(
            [&](Entity entity, auto& position)
            {
                static_assert(
                    std::is_same_v<
                        decltype(position),
                        const Position&>);

                if (entity == horse && position.X == 15.0f)
                    ++horses;

                if (entity == tree && position.X == 35.0f)
                    ++trees;
            });

        Check(horses == 1 && trees == 1,
            "Correct owners and stored changes");

        registry.ForEach<const Position>(
            [](Entity, auto& position)
            {
                static_assert(
                    std::is_same_v<
                        decltype(position),
                        const Position&>);
            });
    }


    void CheckTwoComponentIteration()
    {
        Registry registry;

        const Entity horse = registry.CreateEntity();
        const Entity tree = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();

        Check(registry.AddComponent<Position>(
                horse, {10, 0}),
            "Horse position");

        Check(registry.AddComponent<Position>(
                tree, {50, 0}),
            "Tree position");

        Check(registry.AddComponent<Position>(
                wolf, {20, 0}),
            "Wolf position");

        int visits = 0;

        registry.ForEach<Position, Velocity>(
            [&](Entity, Position&, Velocity&)
            {
                ++visits;
            });

        Check(visits == 0,
            "Missing velocity storage");

        Check(registry.AddComponent<Velocity>(
                wolf, {-4, 0}),
            "Wolf velocity");

        Check(registry.AddComponent<Velocity>(
                horse, {2, 0}),
            "Horse velocity");

        registry.ForEach<Position, const Velocity>(
            [&](Entity, auto& position, auto& velocity)
            {
                static_assert(
                    std::is_same_v<
                        decltype(position),
                        Position&>);

                static_assert(
                    std::is_same_v<
                        decltype(velocity),
                        const Velocity&>);

                position.X += velocity.X * 0.5f;

                ++visits;
            });

        Check(visits == 2,
            "Two moving entities");

        const auto* stationary =
            registry.GetComponent<Position>(tree);

        Check(stationary && stationary->X == 50,
            "Tree stayed still");

        const Registry& view = registry;

        int matches = 0;

        view.ForEach<Velocity, Position>(
            [&](Entity entity, auto& velocity, auto& position)
            {
                static_assert(
                    std::is_same_v<
                        decltype(velocity),
                        const Velocity&>);

                static_assert(
                    std::is_same_v<
                        decltype(position),
                        const Position&>);

                if (entity == horse &&
                    position.X == 11 &&
                    velocity.X == 2)
                {
                    ++matches;
                }

                if (entity == wolf &&
                    position.X == 18 &&
                    velocity.X == -4)
                {
                    ++matches;
                }
            });

        Check(matches == 2,
            "Both entity and component pairs are correct");

        Check(registry.RemoveComponent<Position>(wolf),
            "Remove wolf position");

        visits = 0;

        registry.ForEach<Position, const Velocity>(
            [&](Entity entity, Position&, const Velocity&)
            {
                Check(entity == horse,
                    "Only horse still matches");

                ++visits;
            });

        Check(visits == 1,
            "Skip partial matches");
    }


    void CheckVariadicIteration()
    {
        Registry registry;

        const Entity horse = registry.CreateEntity();
        const Entity tree = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();

        Check(registry.AddComponent<Position>(
                horse, {10, 0}),
            "Horse position");

        Check(registry.AddComponent<Position>(
                tree, {50, 0}),
            "Tree position");

        Check(registry.AddComponent<Position>(
                wolf, {20, 0}),
            "Wolf position");

        Check(registry.AddComponent<Velocity>(
                wolf, {-4, 0}),
            "Wolf velocity");

        Check(registry.AddComponent<Velocity>(
                horse, {2, 0}),
            "Horse velocity");

        int visits = 0;

        auto move = [&](Entity entity,
                        auto& p,
                        auto& v,
                        auto& h)
        {
            static_assert(
                std::is_same_v<decltype(p), Position&>);

            static_assert(
                std::is_same_v<decltype(v), const Velocity&>);

            static_assert(
                std::is_same_v<decltype(h), const Health&>);

            Check(entity == horse && h.HP == 100,
                "Only the horse matches");

            p.X += v.X * 0.5f;

            ++visits;
        };

        registry.ForEach<Position, const Velocity, const Health>(
            move);

        Check(visits == 0,
            "Missing health storage");

        Check(registry.EmplaceComponent<Health>(horse, 100),
            "Horse health");

        registry.ForEach<Position, const Velocity, const Health>(
            move);

        Check(visits == 1,
            "Smallest storage is last");

        Check(registry.EmplaceComponent<Health>(tree, 50),
            "Tree health");

        registry.ForEach<Position, const Velocity, const Health>(
            move);

        Check(visits == 2,
            "Tied sizes run once");

        const Registry& view = registry;

        int reads = 0;

        view.ForEach<Health, Position, Velocity>(
            [&](Entity entity, auto& h, auto& p, auto& v)
            {
                static_assert(
                    std::is_same_v<decltype(h), const Health&>);

                static_assert(
                    std::is_same_v<decltype(p), const Position&>);

                static_assert(
                    std::is_same_v<decltype(v), const Velocity&>);

                Check(entity == horse &&
                    h.HP == 100 &&
                    p.X == 12 &&
                    v.X == 2,
                    "Read back changes in requested order");

                ++reads;
            });

        Check(reads == 1,
            "One complete match");
    }


    void CheckIterationGuard()
    {
        Registry registry;

        EntityCommandBuffer commands{registry};
        EditContext edits{registry};

        const Entity horse = registry.CreateEntity();

        registry.AddComponent<Position>(
            horse,
            Position{1.0f, 2.0f});

        int visits = 0;

        registry.ForEach<Position>(
            [&](Entity entity, Position& position)
            {
                ++visits;

                // Existing component values remain editable.
                position.X += 3.0f;

                Check(
                    registry.CreateEntity() == Entity{},
                    "Create blocked");

                Check(
                    !registry.DestroyEntity(entity),
                    "Destroy blocked");

                Check(
                    !registry.AddComponent<Velocity>(entity),
                    "Add blocked");

                // A nested const query is permitted.
                std::as_const(registry).ForEach<Position>(
                    [&](Entity, const Position& nestedPosition)
                    {
                        Check(
                            nestedPosition.X == 4.0f,
                            "Nested read");

                        Check(
                            registry.IsIterating(),
                            "Nested guard active");
                    });

                // The outer query must still be protected.
                Check(
                    !registry.RemoveComponent<Position>(entity),
                    "Outer guard active");

                // Recording commands remains permitted.
                commands.RemoveComponent<Position>(entity);

                auto velocity =
                    edits.AddComponent<Velocity>(entity);

                velocity->X = 7.0f;

                Check(
                    commands.Playback() == 0 &&
                    commands.PendingCount() == 1,
                    "Command preserved");

                Check(
                    edits.Playback() == 0 &&
                    edits.PendingCount() == 1,
                    "Edit preserved");

                Check(
                    velocity.IsValid() &&
                    edits.HasComponent<Velocity>(entity),
                    "Pending handle preserved");
            });

        Check(
            visits == 1 && !registry.IsIterating(),
            "Query finished");

        Check(
            commands.Playback() == 1 &&
            !registry.HasComponent<Position>(horse),
            "Removal applied");

        Check(
            edits.Playback() == 1,
            "Addition applied");

        const auto* velocity =
            registry.GetComponent<Velocity>(horse);

        Check(
            velocity && velocity->X == 7.0f,
            "Pending value committed");

        // Ensure exceptions release iteration protection.
        struct Stop {};

        bool caught = false;

        try
        {
            std::as_const(registry).ForEach<Velocity>(
                [&](Entity, const Velocity&)
                {
                    Check(
                        !registry.DestroyEntity(horse),
                        "Const query protected");

                    throw Stop{};
                });
        }
        catch (const Stop&)
        {
            caught = true;
        }

        Check(
            caught && registry.DestroyEntity(horse),
            "Exception released guard");
    }

    }

    void RunQueryTests()
    {
        CheckSingleComponentIteration();
        CheckTwoComponentIteration();
        CheckVariadicIteration();
        CheckIterationGuard();
    }
}
