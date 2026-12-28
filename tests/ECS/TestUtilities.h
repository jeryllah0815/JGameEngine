#pragma once

#include <cstdlib>
#include <iostream>
#include <source_location>
#include <string_view>

namespace Tests::ECS
{
    inline void Check(bool passed, std::string_view description,
        std::source_location where = std::source_location::current())
    {
        if (!passed)
        {
            std::cerr << where.file_name() << '(' << where.line() << ") failed - " << description << '\n';
            std::exit(EXIT_FAILURE);
        }
    }
}
