#pragma once

#include "ECS/Commands/DeferredComponent.h"
#include "ECS/Entity.h"
#include "ECS/Registry.h"

namespace Core::ECS::Detail
{
    struct EditEntryBase
    {
        virtual ~EditEntryBase() = default;
    };

    template<typename T>
    struct EditEntry final : EditEntryBase
    {
        EditEntry(Registry& registry, Entity entity)
            : RegistryRef(registry), Target(entity)
        {
        }

        T* Resolve() const
        {
            if (!RegistryRef.IsAlive(Target))
                return nullptr;

            if (IsPending)
                return Pending.Get();

            return RegistryRef.GetComponent<T>(Target);
        }

        Registry& RegistryRef;
        Entity Target;

        bool IsPending = false;
        DeferredComponent<T> Pending;
    };
}
