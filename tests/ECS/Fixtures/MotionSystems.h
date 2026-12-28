#pragma once

#include "ECS/Fixtures/Acceleration.h"
#include "ECS/Fixtures/Position.h"
#include "ECS/Fixtures/Velocity.h"
#include "ECS/Registry.h"
#include "ECS/Entity.h"

namespace Tests::ECS::Fixtures::Systems
{
    inline void UpdateVelocity(
        Core::ECS::Registry& registry,
        float deltaTimeSeconds)
    {
        registry.ForEach<Velocity, const Acceleration>(
            [deltaTimeSeconds](
                Core::ECS::Entity,
                Velocity& velocity,
                const Acceleration& acceleration)
            {
                velocity.X += acceleration.X * deltaTimeSeconds;
                velocity.Y += acceleration.Y * deltaTimeSeconds;
            });
    }

    inline void UpdatePosition(
        Core::ECS::Registry& registry,
        float deltaTimeSeconds)
    {
        registry.ForEach<Position, const Velocity>(
            [deltaTimeSeconds](
                Core::ECS::Entity,
                Position& position,
                const Velocity& velocity)
            {
                position.X += velocity.X * deltaTimeSeconds;
                position.Y += velocity.Y * deltaTimeSeconds;
            });
    }

    inline void StepMotion(
        Core::ECS::Registry& registry,
        float deltaTimeSeconds)
    {
        UpdateVelocity(registry, deltaTimeSeconds);
        UpdatePosition(registry, deltaTimeSeconds);
    }
}
