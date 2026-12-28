#pragma once

#include <memory>

namespace Tests::ECS::Fixtures
{
    struct Health
    {
        int HP;
    };

    struct Resource
    {
        std::unique_ptr<int> Data;
    };
}
