#pragma once

#include <cstddef>

namespace Core::ECS
{
    struct StorageMemoryUsage
    {
        std::size_t ComponentCount = 0;

        std::size_t SparseSize = 0;
        std::size_t SparseCapacity = 0;

        std::size_t EntityCapacity = 0;
        std::size_t ComponentCapacity = 0;

        std::size_t UsedBytes = 0;
        std::size_t ReservedBytes = 0;

        [[nodiscard]]
        std::size_t GetUnusedBytes() const noexcept
        {
            return ReservedBytes - UsedBytes;
        }

        [[nodiscard]]
        double GetUtilization() const noexcept
        {
            if (ReservedBytes == 0)
                return 0.0;

            return static_cast<double>(UsedBytes) / static_cast<double>(ReservedBytes);
        }
    };
}
