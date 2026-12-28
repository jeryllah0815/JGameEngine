#pragma once

#include "ECS/Entity.h"
#include "ECS/Storage/StorageMemoryUsage.h"

namespace Core::ECS
{
    class IComponentStorage
    {
    public:
        virtual ~IComponentStorage() = default;

        virtual bool Remove(Entity entity) = 0;
        [[nodiscard]]
        virtual StorageMemoryUsage GetMemoryUsage() const noexcept = 0;
    };
}
