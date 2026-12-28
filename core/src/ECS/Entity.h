#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>

namespace Core::ECS
{
    // Identifies an entity within one Registry.
    // The same index and generation can exist in another Registry.
    // Does not own the entity or extend its lifetime.
    struct Entity
    {
        std::uint32_t Index = 0;
        std::uint32_t Generation = 0;

        constexpr bool operator==(const Entity&) const = default;
    };

    static_assert(sizeof(Entity) == 8); // Enforces 64-bit handling at compile time

    struct EntityHash
    {
        std::size_t operator()(Entity entity) const noexcept
        {
            // shifts Generation to the left by 32bit then OR the index in
            // Basically forms a 64bit value from the two 32 bit variables
            const auto value = (std::uint64_t{entity.Generation} << 32) | entity.Index;

            return std::hash<std::uint64_t>{}(value);
        }
    };
}
