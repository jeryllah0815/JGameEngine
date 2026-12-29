#include <type_traits>
#include <utility>

#include "ECS/Fixtures/Position.h"
#include "ECS/Fixtures/Velocity.h"
#include "ECS/TestSuites.h"
#include "ECS/TestUtilities.h"
#include "Scene/Scene.h"

namespace Tests::ECS
{
    void RunSceneTests()
    {
        using Fixtures::Position;
        using Fixtures::Velocity;

        Core::Scene scene;
        Core::Scene other;
        auto horse = scene.CreateEntity();
        auto foreign = other.CreateEntity();
        auto copy = horse;

        Check(horse.IsAlive() && foreign.IsAlive(), "Both scenes issued a live entity");
        Check(horse != foreign && copy == horse, "Identity includes the registry");
        Check(!scene.DestroyEntity(foreign), "Foreign entity rejected");
        Check(!Core::SceneEntity{}.IsAlive(), "Default handle is empty");

        auto* position = horse.AddComponent<Position>();
        Check(position != nullptr, "Default position added");
        position->X = 10.0f;
        Check(!copy.AddComponent<Position>(), "Duplicate rejected");
        Check(horse.AddComponent<Velocity>(Velocity{4.0f, 0.0f}), "Velocity added");
        static_assert(std::is_same_v<
            decltype(std::as_const(horse).GetComponent<Position>()),
            const Position*>);

        int visits = 0;
        scene.ForEach<Position, const Velocity>(
            [&](Core::SceneEntity current, Position& p, const Velocity& v)
            {
                ++visits;
                Check(current == horse, "Query preserves scene identity");
                p.X += v.X;
                Check(!scene.DestroyEntity(current), "Destroy blocked during query");
                Check(!current.RemoveComponent<Velocity>(), "Remove blocked during query");
                Check(!scene.CreateEntity().IsAlive(), "Create blocked during query");
            });

        const auto* read = std::as_const(copy).GetComponent<Position>();
        Check(visits == 1 && read && read->X == 14.0f, "Query updated the same entity");
        Check(copy.RemoveComponent<Velocity>() && !horse.HasComponent<Velocity>(),
            "Removal visible through copies");
        Check(scene.DestroyEntity(horse), "Destroyed horse");
        auto replacement = scene.CreateEntity();
        Check(replacement.AddComponent<Position>(), "Replacement has position");
        Check(!copy.IsAlive() && !copy.GetComponent<Position>(),
            "Stale copy cannot read replacement");
        Check(!copy.RemoveComponent<Position>() && !copy.AddComponent<Velocity>(),
            "Stale edits rejected");
        Check(!scene.DestroyEntity(copy) && replacement.HasComponent<Position>(),
            "Replacement survived");
        Check(foreign.IsAlive() && !foreign.HasComponent<Position>(),
            "Other scene unchanged");
    }
}
