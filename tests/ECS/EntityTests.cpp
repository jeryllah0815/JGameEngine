#include <cstdint>

#include "ECS/Entity.h"
#include "ECS/Fixtures/Position.h"
#include "ECS/Fixtures/TestComponents.h"
#include "ECS/Registry.h"
#include "ECS/TestSuites.h"
#include "ECS/TestUtilities.h"

namespace Tests::ECS
{
    namespace
    {
        using namespace Core::ECS;
        using Fixtures::Position;
        using Fixtures::Health;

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

    }

    void RunEntityTests()
    {
        CheckEntityLifetime();
        CheckSlotReuse();
        CheckInvalidHandles();
        CheckSlotGrowth();
        CheckRepeatedReuse();
    }
}
