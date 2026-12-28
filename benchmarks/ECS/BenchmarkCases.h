#pragma once

#include <cstddef>

namespace Benchmarks::ECS
{
    void RunCase(
        std::size_t count,
        std::size_t percent);

    void RunOperationCase(std::size_t count);

    void RunReuseCase(std::size_t count);

    void RunLookupCase(
        std::size_t count,
        std::size_t stride);

    void RunRareComponentMemoryCase();

    void RunEditCase(
        std::size_t count,
        bool preallocate = false);

    void RunBulkEditDestroyCase(std::size_t count);
}
