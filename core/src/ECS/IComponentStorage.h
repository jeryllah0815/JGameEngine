#pragma once

#include "ECS/Entity.h"

namespace Core::ECS
{
    class IComponentStorage
    {
    public:
        virtual ~IComponentStorage() = default;

        virtual bool Remove(Entity entity) = 0;
    };
}
