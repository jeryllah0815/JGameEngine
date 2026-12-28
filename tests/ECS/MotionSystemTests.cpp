#include "ECS/Entity.h"
#include "ECS/Fixtures/Acceleration.h"
#include "ECS/Fixtures/MotionSystems.h"
#include "ECS/Fixtures/Position.h"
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
        using Fixtures::Acceleration;
        namespace FixtureSystems = Fixtures::Systems;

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

    }

    void RunMotionSystemTests()
    {
        CheckMotionSystems();
    }
}
