#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string_view>

#include "ECS/BenchmarkCases.h"

int main(int argc, char** argv)
{
    using namespace Benchmarks::ECS;

    if (argc == 2 && std::string_view{argv[1]} == "--build-info")
    {
#if defined(JGE_ECS_BENCHMARK_RELEASE) && defined(NDEBUG)
        std::cout << "JGE_ECS_BENCHMARK_RELEASE=1\n";
        return EXIT_SUCCESS;
#else
        std::cout << "JGE_ECS_BENCHMARK_RELEASE=0\n";
        return EXIT_FAILURE;
#endif
    }

#ifdef NDEBUG
    std::cout
        << "Assertions disabled. Confirm Release optimization "
           "in the build log.\n";
#else
    std::cout
        << "Assertions enabled. Use this build for validation.\n";
#endif

    std::cout << std::fixed << std::setprecision(3);
    std::cout << std::unitbuf;

    for (const std::size_t count : {1000u, 10000u, 100000u})
    {
        for (const std::size_t percent : {1u, 10u, 100u})
            RunCase(count, percent);

        RunOperationCase(count);
        RunReuseCase(count);

        RunLookupCase(count, 1);
        RunLookupCase(count, 2);
    }

    RunRareComponentMemoryCase();

    for (const std::size_t count : {100u, 1000u, 10000u})
    {
        RunEditCase(count, false);
        RunEditCase(count, true);
    }

    for (const std::size_t count : {1000u, 4000u, 8000u})
    {
        RunBulkEditDestroyCase(count);
    }
}
