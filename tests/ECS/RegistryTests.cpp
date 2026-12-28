#include <memory>
#include <type_traits>
#include <utility>

#include "ECS/Commands/DeferredComponent.h"
#include "ECS/Commands/EntityCommandBuffer.h"
#include "ECS/ComponentType.h"
#include "ECS/Editing/ComponentHandle.h"
#include "ECS/Editing/EditContext.h"
#include "ECS/Entity.h"
#include "ECS/Fixtures/Acceleration.h"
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
        using Fixtures::Acceleration;
        using Fixtures::Health;
        using Fixtures::Resource;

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

    }

    void RunRegistryTests()
    {
        CheckComponentTypeIDs();
        CheckIndependentRegistries();
        CheckStorageGaps();
        CheckRegistry();
        CheckOwnership();
        CheckReentrantConstruction();
    }
}
