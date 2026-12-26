#pragma once

#include "ECS/Registry.h"
#include "ECS/Components/Acceleration.h"
#include "ECS/Components/Position.h"
#include "ECS/Components/Velocity.h"

namespace Core::ECS::Systems
{
    inline void UpdateVelocity(Registry& registry, float dt)
    {
        registry.ForEach<Velocity, const Acceleration>(
            [dt](Entity, Velocity& velocity, const Acceleration& acceleration)
            {
                velocity.X += acceleration.X * dt;
                velocity.Y += acceleration.Y * dt;
            }
        );
    }

    inline void UpdatePosition(Registry& registry, float dt)
    {
        registry.ForEach<Position, const Velocity>(
            [dt](Entity, Position& position, const Velocity& velocity)
            {
                position.X += velocity.X * dt;
                position.Y += velocity.Y * dt;
            }
        );
    }

    inline void StepMotion(Registry& registry, float dt)
    {
        UpdateVelocity(registry, dt);
        UpdatePosition(registry, dt);
    }
}
