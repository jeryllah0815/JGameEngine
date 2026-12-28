#include "ECS/Registry.h"
#include "ECS/Entity.h"
#include "ECS/ComponentType.h"
#include "ECS/Storage/ComponentStorage.h"
#include "ECS/Storage/IComponentStorage.h"
#include "ECS/Editing/EditContext.h"
#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Commands/EntityCommandBuffer.h"
#include "ECS/Commands/DeferredComponent.h"

#include "ECS/Fixtures/Position.h"
#include "ECS/Fixtures/Velocity.h"
#include "ECS/Fixtures/Acceleration.h"
#include "ECS/Fixtures/MotionSystems.h"

#include <cstddef>
#include <cstdlib>
#include <cstdint>
#include <functional>
#include <iostream>
#include <memory>
#include <source_location>
#include <string_view>
#include <type_traits>
#include <utility>

namespace
{
    using namespace Core::ECS;
    using Tests::ECS::Fixtures::Position;
    using Tests::ECS::Fixtures::Velocity;
    using Tests::ECS::Fixtures::Acceleration;
    namespace FixtureSystems = Tests::ECS::Fixtures::Systems;

    static_assert(std::is_default_constructible_v<Registry>);
    static_assert(!std::is_copy_constructible_v<Registry>);
    static_assert(!std::is_copy_assignable_v<Registry>);
    static_assert(!std::is_move_constructible_v<Registry>);
    static_assert(!std::is_move_assignable_v<Registry>);

    static_assert(!std::is_copy_constructible_v<EntityCommandBuffer>);
    static_assert(!std::is_copy_assignable_v<EntityCommandBuffer>);
    static_assert(!std::is_move_constructible_v<EntityCommandBuffer>);
    static_assert(!std::is_move_assignable_v<EntityCommandBuffer>);
    static_assert(!std::is_copy_constructible_v<EditContext>);
    static_assert(!std::is_copy_assignable_v<EditContext>);
    static_assert(!std::is_move_constructible_v<EditContext>);
    static_assert(!std::is_move_assignable_v<EditContext>);

    static_assert(std::is_trivially_copyable_v<Entity>);

    static_assert(std::is_copy_constructible_v<DeferredComponent<Position>>);
    static_assert(std::is_copy_assignable_v<DeferredComponent<Position>>);
    static_assert(std::is_move_constructible_v<DeferredComponent<Position>>);
    static_assert(std::is_copy_constructible_v<ComponentHandle<Position>>);
    static_assert(std::is_copy_assignable_v<ComponentHandle<Position>>);
    static_assert(std::is_move_constructible_v<ComponentHandle<Position>>);

    // Keep checks active in Release builds too.
    void Check(bool passed, std::string_view description,
               std::source_location where = std::source_location::current())
    {
        if (!passed)
        {
            std::cerr << where.file_name() << '(' << where.line() << ") failed - " << description << '\n';
            std::exit(EXIT_FAILURE);
        }
    }

    struct Health
    {
        int HP;
    };

    struct Resource
    {
        std::unique_ptr<int> Data;
    };

    struct ReentrantComponent
    {
        bool DestroySucceeded = false;

        ReentrantComponent(
            Registry& registry,
            Entity entity)
        {
            DestroySucceeded =
                registry.DestroyEntity(entity);
        }
    };

    struct ReentrantEditComponent
    {
        static inline EditContext* Context = nullptr;
        static inline Entity Target{};
        static inline bool DestroyRejected = false;
        static inline bool PlaybackRejected = false;

        ReentrantEditComponent() = default;

        ReentrantEditComponent(ReentrantEditComponent&&) noexcept
        {
            if (auto* context = std::exchange(Context, nullptr))
            {
                DestroyRejected =
                    !context->DestroyEntity(Target);

                PlaybackRejected =
                    context->Playback() == 0;
            }
        }

        ReentrantEditComponent&
        operator=(ReentrantEditComponent&&) noexcept = default;
    };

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

    void CheckRegistry()
    {
        Registry registry;
        const Registry& view = registry;
        const Entity horse = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();
        static_assert(std::is_same_v<decltype(registry.GetComponent<Health>(horse)), Health*>);
        static_assert(std::is_same_v<decltype(view.GetComponent<Health>(horse)), const Health*>);

        Check(horse.Index != 0 && horse != wolf, "Distinct entity IDs");
        Check(!registry.AddComponent<Health>(Entity{}), "Reject null ID");
        Check(!registry.AddComponent<Health>(Entity{wolf.Index + 1, 1}), "Reject unissued ID");
        Check(!view.GetComponent<Health>(horse), "Read before first insertion");
        Check(!view.HasComponent<Health>(horse), "No health initially");
        Check(!registry.RemoveComponent<Health>(horse), "Remove before first insertion");

        Check(registry.EmplaceComponent<Health>(horse, 100) != nullptr, "Horse health");
        Check(!view.GetComponent<Health>(wolf), "Storage exists but wolf has no health");
        Check(registry.AddComponent<Health>(wolf, {150}) != nullptr, "Wolf health");
        Check(!registry.AddComponent<Health>(horse, {999}), "Reject duplicate health");
        Check(registry.AddComponent<Position>(horse) != nullptr, "Default position");

        auto* health = registry.GetComponent<Health>(horse);
        Check(health && health->HP == 100, "Horse retained its original health");
        health->HP -= 30;
        const auto* readOnly = view.GetComponent<Health>(horse);
        Check(readOnly && readOnly->HP == 70, "Const view sees the change");
        Check(view.HasComponent<Health>(horse), "Horse still has health");

        Check(registry.RemoveComponent<Health>(horse), "First removal succeeds");
        // Both previous pointers to the horse's Health are now invalid.
        Check(!registry.RemoveComponent<Health>(horse), "Second removal fails");
        Check(!view.HasComponent<Health>(horse) && !view.GetComponent<Health>(horse), "Health is gone");
        Check(view.HasComponent<Position>(horse), "Other components survive");
        const auto* wolfHealth = view.GetComponent<Health>(wolf);
        Check(wolfHealth && wolfHealth->HP == 150, "Other entities survive");

        Check(registry.EmplaceComponent<Health>(horse, 200) != nullptr, "Reinsert health");
        const auto* fresh = view.GetComponent<Health>(horse);
        Check(fresh && fresh->HP == 200, "Retrieve the new component");

        Registry other;
        const Entity tree = other.CreateEntity();
        Check(tree == horse && !other.HasComponent<Health>(tree), "Independent registries");
    }

    void CheckOwnership()
    {
        Registry registry;
        const Entity horse = registry.CreateEntity();
        auto first = std::make_unique<int>(100);
        auto* stored = registry.EmplaceComponent<Resource>(horse, std::move(first));
        Check(!first && stored && stored->Data && *stored->Data == 100, "Ownership transferred");

        auto second = std::make_unique<int>(200);
        Check(!registry.EmplaceComponent<Resource>(horse, std::move(second)), "Reject duplicate resource");
        Check(second && *second == 200, "Rejected insertion keeps ownership");
    }

    void CheckEntityLifetime()
    {
        Registry registry;

        const Entity horse = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();

        Check(registry.IsAlive(horse), "Empty entity is alive");

        Check(!registry.DestroyEntity(Entity{}), "Reject null ID");
        Check(!registry.DestroyEntity(Entity{wolf.Index + 1, 1}), "Reject unissued ID");

        Check(registry.AddComponent<Position>(horse), "Horse position");

        Check(registry.EmplaceComponent<Health>(horse, 100),
            "Horse health");

        Check(registry.EmplaceComponent<Health>(wolf, 150),
            "Wolf health");

        Check(registry.DestroyEntity(horse), "Destroy horse");
        Check(!registry.IsAlive(horse), "Horse is dead");

        Check(!registry.DestroyEntity(horse),
            "Reject double destruction");

        Check(!registry.GetComponent<Position>(horse),
            "Position removed");

        Check(!registry.HasComponent<Health>(horse),
            "Health removed");

        Check(!registry.AddComponent<Position>(horse),
            "Reject stale ID");

        const auto* health = registry.GetComponent<Health>(wolf);

        Check(health && health->HP == 150,
            "Wolf is unaffected");

        const Entity tree = registry.CreateEntity();

        Check(tree != horse && registry.IsAlive(tree),
            "New ID is live");

        Check(registry.DestroyEntity(tree),
            "Destroy empty entity");
    }

    void CheckSlotReuse()
    {
        Registry registry;

        const Entity horse = registry.CreateEntity();

        Check(registry.DestroyEntity(horse),
            "Destroy horse");

        Check(!registry.DestroyEntity(horse),
            "Reject double destruction");

        const Entity wolf = registry.CreateEntity();

        Check(wolf.Index == horse.Index,
            "Reused slot");

        Check(wolf.Generation == horse.Generation + 1,
            "Advanced generation");

        Check(!registry.IsAlive(horse),
            "Horse stays dead");

        Check(registry.IsAlive(wolf),
            "Wolf is alive");

        Check(registry.EmplaceComponent<Health>(wolf, 150),
            "Wolf health");

        Check(!registry.GetComponent<Health>(horse),
            "No stale read");

        Check(!registry.HasComponent<Health>(horse),
            "No stale membership");

        Check(!registry.RemoveComponent<Health>(horse),
            "No stale removal");

        Check(!registry.AddComponent<Position>(horse),
            "No stale insertion");

        Check(!registry.DestroyEntity(horse),
            "No stale destruction");

        const auto* hp = registry.GetComponent<Health>(wolf);

        Check(hp && hp->HP == 150,
            "Wolf survived");

        const Entity tree = registry.CreateEntity();

        Check(registry.IsAlive(tree) && tree.Index != wolf.Index,
            "No duplicate free index");
    }

    void CheckInvalidHandles()
    {
        Registry registry;

        Check(!registry.IsAlive({}),
            "Null handle");

        Check(!registry.IsAlive({1, 1}),
            "No entity issued yet");

        const Entity horse = registry.CreateEntity();

        Check(!registry.IsAlive({horse.Index + 1, 1}),
            "Past the last slot");

        Check(!registry.IsAlive({horse.Index, 0}),
            "Zero generation");

        const Entity future{
            horse.Index,
            horse.Generation + 1
        };

        Check(!registry.DestroyEntity(future),
            "Reject future generation");

        Check(registry.IsAlive(horse),
            "Horse survived");
    }

    void CheckSlotGrowth()
    {
        Registry registry;

        const Entity horse = registry.CreateEntity();

        Check(registry.EmplaceComponent<Health>(horse, 100),
            "Horse health");

        for (int i = 0; i < 10000; ++i)
        {
            Check(registry.IsAlive(registry.CreateEntity()),
                "Created live entity");
        }

        Check(registry.IsAlive(horse),
            "Original handle survived growth");

        const auto* hp =
            registry.GetComponent<Health>(horse);

        Check(hp && hp->HP == 100,
            "Original health survived growth");
    }

    void CheckRepeatedReuse()
    {
        Registry registry;

        const Entity first = registry.CreateEntity();

        Entity current = first;

        for (std::uint32_t i = 1; i < 1'000'000; ++i)
        {
            Check(registry.DestroyEntity(current),
                "Destroy current entity");

            const Entity next = registry.CreateEntity();

            Check(next.Index == first.Index,
                "Reused the same slot");

            Check(next.Generation == current.Generation + 1,
                "Advanced once");

            Check(!registry.IsAlive(current),
                "Previous handle expired");

            Check(!registry.IsAlive(first),
                "First handle stayed expired");

            Check(registry.IsAlive(next),
                "Replacement is alive");

            current = next;
        }

        Check(current.Generation == 1'000'000,
            "Millionth generation");

        Check(registry.DestroyEntity(current),
            "Destroy final entity");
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

    void CheckMotionSystems()
    {
        Registry registry;

        const Entity horse = registry.CreateEntity();
        const Entity wolf = registry.CreateEntity();
        const Entity tree = registry.CreateEntity();

        Check(registry.AddComponent<Position>(
                horse, {10, 0}),
            "Horse position");

        Check(registry.AddComponent<Position>(
                wolf, {20, 0}),
            "Wolf position");

        Check(registry.AddComponent<Position>(
                tree, {50, 0}),
            "Tree position");

        Check(registry.AddComponent<Velocity>(
                wolf, {-4, 0}),
            "Wolf velocity");

        Check(registry.AddComponent<Velocity>(
                horse, {2, 0}),
            "Horse velocity");

        Check(registry.AddComponent<Acceleration>(
                horse, {4, -8}),
            "Horse acceleration");

        FixtureSystems::StepMotion(registry, 0.5f);

        const auto* v =
            registry.GetComponent<Velocity>(horse);

        const auto* p =
            registry.GetComponent<Position>(horse);

        const auto* w =
            registry.GetComponent<Position>(wolf);

        const auto* t =
            registry.GetComponent<Position>(tree);

        Check(v && v->X == 4 && v->Y == -4,
            "Velocity changed");

        Check(p && p->X == 12 && p->Y == -2,
            "Position used updated velocity");

        Check(w && w->X == 18,
            "Wolf moved without acceleration");

        Check(t && t->X == 50,
            "Tree stayed still");
    }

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

    void TestImmediateDeferredAccess()
    {
        using namespace Core::ECS;

        Registry registry;
        EditContext edits{registry};

        const Entity horse = registry.CreateEntity();

        auto added = edits.AddComponent<Velocity>(horse);

        Check(added.IsValid(), "Pending handle valid");

        added->X = 4.0f;
        added->Y = 5.0f;

        auto retrieved = edits.GetComponent<Velocity>(horse);

        Check(retrieved.IsValid(), "Pending component retrievable");
        Check(retrieved.Get() == added.Get(), "Same pending object");

        retrieved->X += 40.0f;

        Check(added->X == 44.0f, "Modification visible through both handles");
        Check(edits.HasComponent<Velocity>(horse), "Visible in edit context");

        Check(
            !registry.HasComponent<Velocity>(horse),
            "Storage unchanged before playback");

        Check(
            !edits.AddComponent<Velocity>(horse).IsValid(),
            "Duplicate addition rejected");

        Check(edits.PendingCount() == 1, "One command queued");
        Check(edits.Playback() == 1, "Addition applied");

        Check(!added.IsValid(), "Add handle expired");
        Check(!retrieved.IsValid(), "Get handle expired");

        const auto* stored = registry.GetComponent<Velocity>(horse);

        Check(stored != nullptr, "Velocity committed");

        if (stored)
        {
            Check(
                stored->X == 44.0f && stored->Y == 5.0f,
                "Edited value committed");
        }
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

    void CheckComponentTypeIDs()
    {
        const auto positionID =
            GetComponentTypeID<Position>();

        const auto velocityID =
            GetComponentTypeID<Velocity>();

        const auto accelerationID =
            GetComponentTypeID<Acceleration>();

        Check(
            positionID == GetComponentTypeID<Position>(),
            "Position ID remains stable");

        Check(
            velocityID == GetComponentTypeID<Velocity>(),
            "Velocity ID remains stable");

        Check(
            positionID != velocityID,
            "Position and Velocity have different IDs");

        Check(
            positionID != accelerationID,
            "Position and Acceleration have different IDs");

        Check(
            velocityID != accelerationID,
            "Velocity and Acceleration have different IDs");
    }

    void CheckIndependentRegistries()
    {
        Registry first;
        Registry second;

        const Entity horse = first.CreateEntity();
        const Entity car = second.CreateEntity();

        Check(
            first.AddComponent<Position>(
                horse,
                Position{10.0f, 20.0f}) != nullptr,
            "First registry position added");

        Check(
            second.AddComponent<Velocity>(
                car,
                Velocity{4.0f, 5.0f}) != nullptr,
            "Second registry velocity added");

        Check(
            first.HasComponent<Position>(horse),
            "First registry owns Position");

        Check(
            !first.HasComponent<Velocity>(horse),
            "First registry has no Velocity");

        Check(
            second.HasComponent<Velocity>(car),
            "Second registry owns Velocity");

        Check(
            !second.HasComponent<Position>(car),
            "Second registry has no Position");

        Check(
            first.DestroyEntity(horse),
            "First registry destruction succeeds");

        Check(
            second.IsAlive(car),
            "Second registry entity remains alive");

        Check(
            second.DestroyEntity(car),
            "Second registry destruction succeeds");
    }

    void CheckStorageGaps()
    {
        struct FirstComponent
        {
            int Value = 0;
        };

        struct SecondComponent
        {
            int Value = 0;
        };

        struct ThirdComponent
        {
            int Value = 0;
        };

        const auto firstID =
            GetComponentTypeID<FirstComponent>();

        const auto secondID =
            GetComponentTypeID<SecondComponent>();

        const auto thirdID =
            GetComponentTypeID<ThirdComponent>();

        Check(
            firstID < secondID && secondID < thirdID,
            "New component IDs assigned consecutively in order");

        Registry registry;

        const Entity entity = registry.CreateEntity();

        Check(
            registry.AddComponent<ThirdComponent>(
                entity,
                ThirdComponent{42}) != nullptr,
            "High ID component added");

        Check(
            registry.GetComponent<FirstComponent>(entity)
                == nullptr,
            "First empty slot returns nullptr");

        Check(
            registry.GetComponent<SecondComponent>(entity)
                == nullptr,
            "Second empty slot returns nullptr");

        const auto* third =
            registry.GetComponent<ThirdComponent>(entity);

        Check(
            third && third->Value == 42,
            "Third component accessible");

        Check(
            registry.DestroyEntity(entity),
            "Destruction skips empty storage slots");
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

    void CheckEditPresenceAndRemoval()
    {
        Registry registry;
        EditContext edits{registry};

        const Entity horse = registry.CreateEntity();

        registry.AddComponent<Position>(
            horse,
            Position{1.0f, 2.0f});

        const EditContext& readOnlyEdits = edits;

        Check(
            readOnlyEdits.HasComponent<Position>(horse),
            "Committed component visible");

        Check(
            edits.RemoveComponent<Position>(horse),
            "Removal works without prior GetComponent");

        Check(
            !edits.HasComponent<Position>(horse),
            "Pending removal hides component");

        Check(
            registry.HasComponent<Position>(horse),
            "Committed component remains until playback");

        auto replacement = edits.AddComponent(
            horse,
            Position{10.0f, 20.0f});

        Check(
            replacement.IsValid(),
            "Replacement pending");

        replacement->X = 30.0f;

        Check(
            edits.HasComponent<Position>(horse),
            "Pending replacement visible");

        Check(
            edits.Playback() == 2,
            "Removal and replacement applied");

        Check(
            !replacement.IsValid(),
            "Replacement handle expires");

        const auto* stored =
            registry.GetComponent<Position>(horse);

        Check(
            stored && stored->X == 30.0f,
            "Replacement value committed");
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

    void CheckCachedEditHandleLifetime()
    {
        Registry registry;
        EditContext edits{registry};

        const Entity horse = registry.CreateEntity();

        registry.AddComponent(
            horse,
            Position{1.0f, 2.0f});

        auto original =
            edits.GetComponent<Position>(horse);

        // Force the committed component storage to grow.
        for (int i = 0; i < 4096; ++i)
        {
            const Entity other = registry.CreateEntity();

            registry.AddComponent(
                other,
                Position{});
        }

        Check(
            original.Get() && original->X == 1.0f,
            "Handle resolves after storage growth");

        Check(
            edits.RemoveComponent<Position>(horse),
            "Removal queued");

        Check(
            !original.IsValid(),
            "Removal invalidates old handle");

        auto replacement = edits.AddComponent(
            horse,
            Position{10.0f, 20.0f});

        auto second =
            edits.GetComponent<Position>(horse);

        second->X = 30.0f;

        Check(
            replacement.Get() == second.Get(),
            "Pending handles share value");

        Check(
            !original.IsValid(),
            "Replacement does not revive old handle");

        Check(
            edits.Playback() == 2,
            "Replacement committed");

        Check(
            !replacement && !second,
            "Playback expires pending handles");

        auto committed =
            edits.GetComponent<Position>(horse);

        Check(
            committed.Get() && committed->X == 30.0f,
            "Committed handle resolves");

        Check(
            edits.Playback() == 0,
            "No commands applied");

        Check(
            !committed,
            "Empty playback also expires handles");

        ComponentHandle<Position> escaped;

        {
            EditContext temporary{registry};

            escaped =
                temporary.GetComponent<Position>(horse);

            Check(
                escaped.IsValid(),
                "Temporary context handle valid");
        }

        Check(
            !escaped,
            "Context destruction expires handle");

        auto doomed =
            edits.GetComponent<Position>(horse);

        Check(
            edits.DestroyEntity(horse),
            "Destruction queued");

        Check(
            !doomed,
            "Queued destruction invalidates handle");

        Check(
            edits.Playback() == 1,
            "Destruction committed");
    }

    void CheckReentrantConstruction()
    {
        Registry registry;

        const Entity entity = registry.CreateEntity();

        auto* component =
            registry.EmplaceComponent<ReentrantComponent>(
                entity,
                registry,
                entity);

        Check(
            component != nullptr,
            "Component construction succeeds");

        Check(
            !component->DestroySucceeded,
            "Recursive destruction is rejected");

        Check(
            registry.IsAlive(entity),
            "Entity remains alive after construction");

        Check(
            registry.HasComponent<ReentrantComponent>(entity),
            "Component belongs to a live entity");

        Check(
            registry.DestroyEntity(entity),
            "Normal destruction works after construction");

        Check(
            !registry.HasComponent<ReentrantComponent>(entity),
            "Destruction removes the component");
    }

    void CheckEditContextReentrancy()
    {
        Registry registry;
        EditContext edits{registry};

        const Entity entity = registry.CreateEntity();

        ReentrantEditComponent::Target = entity;
        ReentrantEditComponent::DestroyRejected = false;
        ReentrantEditComponent::PlaybackRejected = false;
        ReentrantEditComponent::Context = &edits;

        auto component =
            edits.AddComponent<ReentrantEditComponent>(entity);

        Check(
            component.IsValid(),
            "Outer addition returns a valid handle");

        Check(
            ReentrantEditComponent::DestroyRejected,
            "Recursive destruction is rejected");

        Check(
            ReentrantEditComponent::PlaybackRejected,
            "Recursive playback is rejected");

        Check(
            registry.IsAlive(entity),
            "Entity survives recursive destruction attempt");

        Check(
            edits.PendingCount() == 1,
            "Rejected callbacks preserve the pending addition");

        Check(
            edits.Playback() == 1,
            "Normal playback commits the component");

        Check(
            !component.IsValid(),
            "Playback expires the temporary handle");

        Check(
            registry.HasComponent<ReentrantEditComponent>(entity),
            "Component exists after playback");

        Check(
            edits.DestroyEntity(entity),
            "Context accepts operations after playback");

        Check(
            edits.Playback() == 1,
            "Later destruction commits successfully");

        Check(
            !registry.IsAlive(entity),
            "Entity is destroyed");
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

    void CheckGroupedEditEntries()
    {
        Registry registry;
        EditContext edits{registry};

        const Entity horse = registry.CreateEntity();
        const Entity tree = registry.CreateEntity();

        registry.EmplaceComponent<Position>(
            horse, Position{1.0f, 2.0f});

        registry.EmplaceComponent<Velocity>(
            horse, Velocity{3.0f, 4.0f});

        registry.EmplaceComponent<Position>(
            tree, Position{5.0f, 6.0f});

        auto position = edits.GetComponent<Position>(horse);
        auto velocity = edits.GetComponent<Velocity>(horse);
        auto treePosition = edits.GetComponent<Position>(tree);

        Check(
            position && velocity && treePosition,
            "Different grouped components resolve");

        Check(
            edits.RemoveComponent<Position>(horse),
            "Remove one grouped component");

        Check(
            !position && velocity,
            "Removal only expires matching handles");

        Check(
            !edits.HasComponent<Position>(horse),
            "Removal marker hides position");

        auto replacement = edits.AddComponent(
            horse, Position{7.0f, 8.0f});

        Check(
            replacement && replacement->X == 7.0f,
            "Re-add replaces removal marker");

        Check(
            edits.DestroyEntity(horse),
            "Destroy grouped entity");

        Check(
            !replacement && !velocity,
            "Destroy expires every handle for that entity");

        Check(
            treePosition && treePosition->X == 5.0f,
            "Destroy preserves other entity entries");

        Check(
            registry.IsAlive(horse),
            "Destruction remains deferred");

        Check(
            !edits.GetComponent<Position>(horse),
            "Destroyed entity stays hidden");

        Check(
            edits.Playback() == 3,
            "Remove, add and destroy execute in order");

        Check(
            !registry.IsAlive(horse) && registry.IsAlive(tree),
            "Only target entity destroyed");

        Check(
            !treePosition,
            "Playback expires remaining context handles");
    }

    void CheckReservation()
    {
        Registry registry;
        const Entity entity = registry.CreateEntity();

        EntityCommandBuffer commands{registry};

        Check(
            commands.Reserve(16),
            "Idle command buffer accepts reservation");

        auto pending = commands.AddComponent<Position>(entity);
        Position* payload = pending.Get();

        Check(
            commands.Reserve(256),
            "Command buffer can grow with pending commands");

        Check(
            pending.Get() == payload &&
            commands.PendingCount() == 1,
            "Reservation preserves payload and command");

        Check(
            commands.Playback() == 1,
            "Reserved command buffer plays back");

        EditContext edits{registry};

        Check(
            edits.Reserve(16, 16, 16),
            "Idle edit context accepts reservation");

        auto position = edits.GetComponent<Position>(entity);
        auto velocity = edits.AddComponent<Velocity>(entity);

        Check(
            position && velocity,
            "Committed and pending handles are valid");

        Check(
            edits.Reserve(256, 256, 256),
            "Context can reserve with live handles");

        Check(
            position && velocity,
            "Reservation preserves edit handles");

        Check(
            edits.HasComponent<Velocity>(entity),
            "Pending component remains visible");

        Check(
            edits.RemoveComponent<Velocity>(entity),
            "Pending component can be removed");

        Check(
            !edits.HasComponent<Velocity>(entity),
            "Removal marker remains effective");

        Check(
            edits.Playback() == 2,
            "Reserved context preserves command order");

        Check(
            !registry.HasComponent<Velocity>(entity),
            "Addition followed by removal leaves no component");
    }
}

int main()
{
    CheckComponentTypeIDs();
    CheckIndependentRegistries();
    CheckStorageGaps();

    CheckStorage();
    CheckStorageRemovalAndReuse();
    CheckStorageMemoryUsage();

    CheckRegistry();
    CheckOwnership();
    CheckEntityLifetime();
    CheckSlotReuse();
    CheckInvalidHandles();
    CheckSlotGrowth();
    CheckRepeatedReuse();

    CheckSingleComponentIteration();
    CheckTwoComponentIteration();
    CheckVariadicIteration();
    CheckIterationGuard();

    CheckMotionSystems();

    CheckDeferredDestruction();
    CheckStaleDestroyCommand();

    CheckCommandOrder();
    CheckDeferredCreation();

    TestImmediateDeferredAccess();
    CheckEditPresenceAndRemoval();
    CheckDeferredComponentExpiry();
    CheckCachedEditHandleLifetime();

    CheckReentrantConstruction();
    CheckEditContextReentrancy();
    CheckCommandBufferReentrancy();
    CheckDeferredHandleAccess();
    CheckGroupedEditEntries();

    CheckReservation();

    std::cout << "ECS regression checks passed\n";
}
