#pragma once

#include <cstdint>

namespace Benchmarks::ECS
{
    struct BenchPosition
    {
        std::uint64_t X = 0;
    };

    struct BenchVelocity
    {
        std::uint64_t X = 1;
    };
}
