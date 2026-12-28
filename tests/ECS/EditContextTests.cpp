#include <utility>

#include "ECS/Commands/EntityCommandBuffer.h"
#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Editing/EditContext.h"
#include "ECS/Entity.h"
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

        struct TeardownProbe
        {
            EditContext* Context = nullptr;
            Entity Target{};
            bool* Visible = nullptr;

            ~TeardownProbe()
            {
                if (Context)
                    *Visible = Context->HasComponent<Position>(Target);
            }
        };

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

        void CheckEditContextTeardown()
        {
            Registry registry;

            const Entity horse = registry.CreateEntity();

            Check(
                registry.AddComponent<Position>(horse),
                "Position added");

            bool visible = true;

            {
                EditContext edits{registry};

                auto pending = edits.AddComponent<TeardownProbe>(horse);

                Check(
                    pending.IsValid(),
                    "Probe queued");

                pending->Context = &edits;
                pending->Target = horse;
                pending->Visible = &visible;

                Check(
                    edits.DestroyEntity(horse),
                    "Destruction queued");

                Check(
                    !edits.HasComponent<Position>(horse),
                    "Horse hidden");

                // Leave without playback so teardown destroys the queued payload.
            }

            Check(
                !visible,
                "Horse stays hidden during context teardown");

            Check(
                registry.HasComponent<Position>(horse),
                "No changes committed");
        }
    }

    void RunEditContextTests()
    {
        TestImmediateDeferredAccess();
        CheckEditPresenceAndRemoval();
        CheckCachedEditHandleLifetime();
        CheckEditContextReentrancy();
        CheckGroupedEditEntries();
        CheckReservation();
        CheckEditContextTeardown();
    }
}
