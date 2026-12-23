#pragma once

#include <unordered_map>

#include "ECS/Entity.h"
#include "ECS/Components/Position.h"

namespace Core::ECS
{
    class Registry
    {
    public:
        Entity CreateEntity()
        {
            return m_NextEntity++;
        }

    private:
        Entity m_NextEntity = 1;
    };
}
