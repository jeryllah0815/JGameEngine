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
        float dt)
    {
        registry.ForEach<Velocity, const Acceleration>(
            [dt](
                Core::ECS::Entity,
                Velocity& velocity,
                const Acceleration& acceleration)
            {
                velocity.X += acceleration.X * dt;
                velocity.Y += acceleration.Y * dt;
            });
    }

    inline void UpdatePosition(
        Core::ECS::Registry& registry,
        float dt)
    {
        registry.ForEach<Position, const Velocity>(
            [dt](
                Core::ECS::Entity,
                Position& position,
                const Velocity& velocity)
            {
                position.X += velocity.X * dt;
                position.Y += velocity.Y * dt;
            });
    }

    inline void StepMotion(
        Core::ECS::Registry& registry,
        float dt)
    {
        UpdateVelocity(registry, dt);
        UpdatePosition(registry, dt);
    }
}
