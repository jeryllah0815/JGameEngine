#pragma once

#include <cstdint>
#include <vector>

#include "Vertex.h"

namespace Core
{
    struct MeshData
    {
        std::vector<Vertex> Vertices;
        std::vector<uint32_t> Indices;
    };
}
