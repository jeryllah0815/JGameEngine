#include <type_traits>
#include <utility>

#include "ECS/Fixtures/Position.h"
#include "ECS/Fixtures/Velocity.h"
#include "ECS/TestSuites.h"
#include "ECS/TestUtilities.h"
#include "Scene/Scene.h"
#include "Scene/SceneEdit.h"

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

    void RunSceneEditTests()
    {
        using Fixtures::Position;

        Core::Scene scene;
        Core::Scene other;
        auto horse = scene.CreateEntity();
        auto foreign = other.CreateEntity();
        auto doomed = scene.CreateEntity();

        Check(scene.DestroyEntity(doomed), "Doomed entity destroyed");

        auto edits = scene.BeginEdit();

        Check(!edits.AddComponent<Position>(foreign).IsValid(),
            "Foreign add rejected");
        Check(!edits.HasComponent<Position>(foreign),
            "Foreign query rejected");
        Check(!edits.DestroyEntity(foreign),
            "Foreign destroy rejected");

        auto pending = edits.AddComponent<Position>(horse, 3.0f, 4.0f);
        Check(pending.IsValid() && pending->X == 3.0f && pending->Y == 4.0f,
            "Pending position visible through edit phase");
        Check(edits.HasComponent<Position>(horse),
            "Pending membership visible");
        Check(!horse.HasComponent<Position>(),
            "Committed storage unchanged before playback");

        pending->X = 7.0f;
        auto fetched = edits.GetComponent<Position>(horse);
        Check(fetched.IsValid() && fetched->X == 7.0f,
            "Pending component retrievable");

        Check(edits.PendingCount() == 1, "One queued command");
        Check(edits.Playback() == 1, "Playback applies pending addition");
        Check(!pending.IsValid() && !fetched.IsValid(),
            "Playback expires handles");

        const auto* stored = horse.GetComponent<Position>();
        Check(stored && stored->X == 7.0f,
            "Committed component reflects pending edits");

        Check(!edits.AddComponent<Position>(horse).IsValid(),
            "Duplicate addition rejected after playback");
        Check(!edits.AddComponent<Position>(doomed).IsValid(),
            "Stale add rejected through edit phase");
        Check(!edits.DestroyEntity(doomed),
            "Stale handle cannot be destroyed through edit phase");
        Check(horse.IsAlive() && foreign.IsAlive(),
            "Unrelated entities remain alive");

        auto pendingDestroy = scene.CreateEntity();
        Check(pendingDestroy.IsAlive(), "Pending-destroy entity exists");

        Check(edits.DestroyEntity(pendingDestroy), "Destruction queued");
        Check(!edits.HasComponent<Position>(pendingDestroy),
            "Pending-destroyed entity has no visible components");
        Check(pendingDestroy.IsAlive(),
            "Committed entity remains alive before playback");
        Check(!edits.DestroyEntity(pendingDestroy),
            "Duplicate destruction rejected");
        Check(!edits.AddComponent<Position>(pendingDestroy, 1.0f, 2.0f).IsValid(),
            "Add to pending-destroyed entity rejected");

        Check(edits.Playback() == 1, "Queued destruction applied");
        Check(!pendingDestroy.IsAlive(), "Destruction committed");
        Check(!edits.HasComponent<Position>(pendingDestroy),
            "Destroyed entity invisible after playback");

        auto worker = scene.CreateEntity();
        Check(worker.AddComponent<Position>(Position{2.0f, 3.0f}) != nullptr,
            "Worker position added");

        Check(edits.RemoveComponent<Position>(worker), "Queued removal accepted");
        Check(!edits.HasComponent<Position>(worker),
            "Removal visible in edit phase");
        Check(worker.HasComponent<Position>(),
            "Committed component stays until playback");
        Check(edits.Playback() == 1, "Queued removal applied");
        Check(!worker.HasComponent<Position>(), "Removal committed");
    }
}
