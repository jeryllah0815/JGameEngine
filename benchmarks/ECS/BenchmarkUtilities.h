#pragma once

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <ratio>
#include <string_view>
#include <vector>

namespace Benchmarks::ECS
{
    inline constexpr std::size_t WarmupCount = 10;
    inline constexpr std::size_t SampleCount = 100;

    inline void Require(
        bool condition,
        std::string_view message)
    {
        if (!condition)
        {
            std::cerr
                << "Benchmark validation failed - "
                << message
                << '\n';

            std::exit(EXIT_FAILURE);
        }
    }

    struct Timings
    {
        std::vector<double> Samples;

        Timings()
        {
            Samples.reserve(SampleCount);
        }

        template<typename Function>
        void Record(Function&& function)
        {
            const auto start =
                std::chrono::steady_clock::now();

            function();

            const auto end =
                std::chrono::steady_clock::now();

            Samples.push_back(
                std::chrono::duration<double, std::micro>(
                    end - start).count());
        }

        void Print(std::string_view name)
        {
            Require(
                !Samples.empty(),
                "No timing samples recorded");

            std::sort(Samples.begin(), Samples.end());

            const auto count = Samples.size();
            const auto middle = count / 2;

            const double median =
                count % 2 != 0
                    ? Samples[middle]
                    : (Samples[middle - 1] + Samples[middle]) / 2.0;

            // Nearest-rank 95th percentile.
            const auto p95Index = count - count / 20 - 1;

            std::cout
                << name
                << ", median_us=" << median
                << ", p95_us=" << Samples[p95Index]
                << '\n';
        }
    };
}
