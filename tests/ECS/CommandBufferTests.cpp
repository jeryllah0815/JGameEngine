#include <functional>
#include <memory>
#include <utility>

#include "ECS/Commands/DeferredComponent.h"
#include "ECS/Commands/EntityCommandBuffer.h"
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
        using Fixtures::Resource;

    struct CommandCallbackComponent
    {
        static inline std::function<void()>* OnMove = nullptr;

        CommandCallbackComponent() = default;

        CommandCallbackComponent(CommandCallbackComponent&&) noexcept
        {
            if (auto* callback = std::exchange(OnMove, nullptr))
                (*callback)();
        }

        CommandCallbackComponent&
        operator=(CommandCallbackComponent&&) noexcept = default;
    };

    void CheckDeferredDestruction()
    {
        Registry registry;
        EntityCommandBuffer commands{registry};

        const Entity horse = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();
        const Entity tree = registry.CreateEntity();

        Check(registry.EmplaceComponent<Health>(horse, 0),
            "Horse health");

        Check(registry.EmplaceComponent<Health>(wolf, 50),
            "Wolf health");

        Check(registry.EmplaceComponent<Health>(tree, -5),
            "Tree health");

        Check(registry.AddComponent<Position>(horse),
            "Horse position");

        int visits = 0;

        registry.ForEach<const Health>(
            [&](Entity entity, const Health& health)
            {
                ++visits;

                if (health.HP <= 0)
                    commands.DestroyEntity(entity);
            });

        Check(visits == 3,
            "Visited every entity");

        Check(commands.PendingCount() == 2,
            "Two requests recorded");

        Check(registry.IsAlive(horse) &&
            registry.IsAlive(tree),
            "Still alive");

        Check(registry.HasComponent<Position>(horse),
            "Components still present");

        commands.DestroyEntity(horse);

        Check(commands.PendingCount() == 3,
            "Duplicate is recorded");

        Check(commands.Playback() == 2,
            "Two distinct entities destroyed");

        Check(!registry.IsAlive(horse) &&
            !registry.IsAlive(tree),
            "Expired");

        Check(!registry.HasComponent<Position>(horse),
            "Position removed");

        const auto* health =
            registry.GetComponent<Health>(wolf);

        Check(health && health->HP == 50,
            "Survivor unchanged");

        Check(commands.PendingCount() == 0,
            "Buffer cleared");

        Check(commands.Playback() == 0,
            "Empty playback");
    }


    void CheckStaleDestroyCommand()
    {
        Registry registry;
        EntityCommandBuffer commands{registry};

        const Entity horse = registry.CreateEntity();

        commands.DestroyEntity(horse);

        Check(registry.DestroyEntity(horse),
            "Immediate removal outside query");

        const Entity dragon = registry.CreateEntity();

        Check(dragon.Index == horse.Index &&
            dragon != horse,
            "Reused slot");

        Check(commands.Playback() == 0,
            "Rejected stale command");

        Check(registry.IsAlive(dragon),
            "Replacement survived");
    }


    void CheckCommandOrder()
    {
        Registry registry;
        EntityCommandBuffer commands{registry};

        const Entity horse = registry.CreateEntity();

        commands.AddComponent(horse, Health{100});
        commands.RemoveComponent<Health>(horse);

        Check(!registry.HasComponent<Health>(horse),
            "Still deferred");

        Check(commands.Playback() == 2,
            "Add then remove");

        Check(!registry.HasComponent<Health>(horse),
            "Health removed");

        commands.RemoveComponent<Health>(horse);
        commands.AddComponent(horse, Health{25});

        Check(commands.Playback() == 1,
            "Missing remove skipped");

        const auto* hp =
            registry.GetComponent<Health>(horse);

        Check(hp && hp->HP == 25,
            "Health added last");

        commands.DestroyEntity(horse);
        commands.AddComponent(horse, Health{99});

        Check(commands.Playback() == 1,
            "Cannot add after destruction");

        Check(!registry.IsAlive(horse),
            "Horse is gone");
    }


    void CheckDeferredCreation()
    {
        Registry registry;
        EntityCommandBuffer commands{registry};

        commands.CreateEntity(
            Position{10, 0},
            Velocity{2, 0});

        int visits = 0;

        Entity spawned{};

        auto find = [&](Entity entity,
                        const Position& p,
                        const Velocity& v)
        {
            Check(p.X == 10 && v.X == 2,
                "Initial components");

            spawned = entity;

            ++visits;
        };

        registry.ForEach<const Position, const Velocity>(find);

        Check(visits == 0,
            "No entity before playback");

        Check(commands.Playback() == 1,
            "One spawn command");

        registry.ForEach<const Position, const Velocity>(find);

        Check(visits == 1 && registry.IsAlive(spawned),
            "Spawn visible");

        commands.AddComponent(
            spawned,
            Resource{std::make_unique<int>(42)});

        Check(commands.Playback() == 1,
            "Move-only add");

        const auto* resource =
            registry.GetComponent<Resource>(spawned);

        Check(resource &&
            resource->Data &&
            *resource->Data == 42,
            "Ownership preserved");

        commands.CreateEntity(
            Health{1},
            Health{2});

        Check(commands.Playback() == 0,
            "Duplicate component rejected");

        int leftovers = 0;

        registry.ForEach<const Health>(
            [&](Entity, const Health&)
            {
                ++leftovers;
            });

        Check(leftovers == 0,
            "No partial spawn");
    }


    void CheckCommandBufferReentrancy()
    {
        Registry registry;
        EntityCommandBuffer commands{registry};

        const Entity entity = registry.CreateEntity();
        const Entity victim = registry.CreateEntity();

        commands.DestroyEntity(victim);

        std::function<void()> duringRecording = [&]
        {
            Check(
                !commands.CanPlayback(),
                "Playback unavailable during command recording");

            Check(
                commands.Playback() == 0,
                "Recursive playback during recording is rejected");

            auto nested = commands.AddComponent<Velocity>(entity);

            Check(
                !nested.IsValid(),
                "Recursive recording is rejected");

            Check(
                commands.PendingCount() == 1,
                "Rejected recursion preserves existing commands");

            Check(
                !commands.Reserve(128),
                "Reservation during recording is rejected");
        };

        CommandCallbackComponent::OnMove = &duringRecording;

        auto pending =
            commands.AddComponent<CommandCallbackComponent>(entity);

        Check(
            pending.IsValid(),
            "Outer recording succeeds");

        Check(
            commands.Playback() == 2,
            "Original destruction and addition both execute");

        Check(
            !registry.IsAlive(victim),
            "Original destruction remains queued");

        const Entity second = registry.CreateEntity();

        auto secondPending =
            commands.AddComponent<CommandCallbackComponent>(second);

        Check(
            secondPending.IsValid(),
            "Second component is queued");

        std::function<void()> duringPlayback = [&]
        {
            Check(
                !commands.CanPlayback(),
                "Nested playback unavailable during playback");

            Check(
                commands.Playback() == 0,
                "Recursive playback is rejected");

            auto nextBatch = commands.AddComponent<Velocity>(second);

            Check(
                nextBatch.IsValid(),
                "Playback callback can record for the next batch");

            Check(
                !commands.Reserve(128),
                "Reservation during playback is rejected");
        };

        CommandCallbackComponent::OnMove = &duringPlayback;

        Check(
            commands.Playback() == 1,
            "Current batch executes once");

        Check(
            commands.PendingCount() == 1,
            "Callback command remains pending");

        Check(
            !registry.HasComponent<Velocity>(second),
            "New command has not executed prematurely");

        Check(
            commands.Playback() == 1,
            "Next batch executes successfully");

        Check(
            registry.HasComponent<Velocity>(second),
            "Next-batch component exists");
    }


    void CheckDeferredComponentExpiry()
    {
        Registry registry;
        EntityCommandBuffer commands{registry};

        const Entity horse = registry.CreateEntity();

        auto pending = commands.AddComponent(
            horse,
            Position{4.0f, 5.0f});

        Check(
            pending.Get() != nullptr,
            "Pending value accessible");

        pending->X = 44.0f;

        Check(
            commands.Playback() == 1,
            "Pending component committed");

        Check(
            !pending.IsValid(),
            "Deferred handle expired");

        Check(
            pending.Get() == nullptr,
            "Expired Get returns nullptr");

        const auto* stored =
            registry.GetComponent<Position>(horse);

        Check(
            stored && stored->X == 44.0f,
            "Pending edits committed");
    }


    void CheckDeferredHandleAccess()
    {
        DeferredComponent<Position> empty;

        Check(
            empty.Get() == nullptr && !empty.IsValid(),
            "Default deferred handle is invalid");

        Registry registry;
        const Entity entity = registry.CreateEntity();

        DeferredComponent<Position> escaped;

        {
            EntityCommandBuffer commands{registry};

            auto pending = commands.AddComponent(
                entity,
                Position{4.0f, 5.0f});

            Check(
                pending.IsValid(),
                "Recorded component has a valid handle");

            Check(
                std::addressof(*pending) == pending.Get(),
                "Dereference and Get resolve the same payload");

            (*pending).X = 44.0f;

            Check(
                pending->X == 44.0f,
                "Both dereference operators access the same value");

            escaped = pending;

            Check(
                escaped.Get() == pending.Get(),
                "Copied handles reference the same payload");
        }

        Check(
            escaped.Get() == nullptr && !escaped.IsValid(),
            "Command-buffer destruction expires escaped handles");

        Check(
            !registry.HasComponent<Position>(entity),
            "Unplayed component was never committed");
    }

    }

    void RunCommandBufferTests()
    {
        CheckDeferredDestruction();
        CheckStaleDestroyCommand();
        CheckCommandOrder();
        CheckDeferredCreation();
        CheckCommandBufferReentrancy();
        CheckDeferredComponentExpiry();
        CheckDeferredHandleAccess();
    }
}
