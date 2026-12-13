#pragma once
#include <cstdint>

namespace Core
{
    class Mesh
    {  
    public:
        virtual ~Mesh() = default;
        virtual uint32_t GetIndexCount() const = 0;
    };
}