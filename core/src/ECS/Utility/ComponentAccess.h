#pragma once

#include <cassert>
#include <cstdlib>

namespace Core::ECS::Utility
{
    template<typename T>
    [[nodiscard]]
    T* RequireComponent(T* value) noexcept
    {
        assert(value && "Accessing an invalid component handle");

        if (!value)
            std::abort();

        return value;
    }
}
