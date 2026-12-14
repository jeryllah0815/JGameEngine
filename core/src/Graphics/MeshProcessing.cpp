#include "pch.h"
#include "MeshProcessing.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <map>
#include <utility>
#include <vector>

#include <mikktspace.h>

#include "Debug/Assert.h"

namespace
{
    using CornerList = std::vector<Core::Vertex>;

    CornerList& GetCorners(const SMikkTSpaceContext* context)
    {
        return *static_cast<CornerList*>(context->m_pUserData);
    }

    Core::Vertex& GetCorner(
        const SMikkTSpaceContext* context,
        int face,
        int corner)
    {
        return GetCorners(context)[static_cast<size_t>(face) * 3 + static_cast<size_t>(corner)];
    }
}

namespace Core::MeshProcessing
{
    void GenerateTangents(MeshData& mesh)
    {
        ENGINE_CORE_ASSERT(
            !mesh.Indices.empty() &&
            mesh.Indices.size() % 3 == 0,
            "Tangent generation requires indexed triangles!");

        ENGINE_CORE_ASSERT(
            mesh.Indices.size() / 3 <= 
                static_cast<size_t>(std::numeric_limits<int>::max()),
            "Too many triangles for MikkTSpace!");

        CornerList corners;
        corners.reserve(mesh.Indices.size());

        for (const uint32_t index : mesh.Indices)
        {
            ENGINE_CORE_ASSERT(index < mesh.Vertices.size(), "Tangent generation encountered invalid index!");

            Vertex vertex = mesh.Vertices[index];

            for (const float value : vertex.Position)
            {
                ENGINE_CORE_ASSERT(std::isfinite(value), "Tangent generation requires finite positions!");
            }

            for (const float value : vertex.TexCoord)
            {
                ENGINE_CORE_ASSERT(std::isfinite(value), "Tangent generation requires finite UVs!");
            }

            double normalLengthSquared = 0.0;

            for (const float value : vertex.Normal)
            {
                ENGINE_CORE_ASSERT(std::isfinite(value), "Tangent generation requires finite normals");

                normalLengthSquared += static_cast<double>(value) * value;
            }

            ENGINE_CORE_ASSERT(normalLengthSquared > 0.0, "Tangent generation requires nonzero normals!");

            const double normalLength = std::sqrt(normalLengthSquared);

            for (float& value : vertex.Normal)
            {
                value = static_cast<float>(value / normalLength);
            }
            
            corners.push_back(vertex);
        }

        SMikkTSpaceInterface interface{};

        interface.m_getNumFaces = 
            [](const SMikkTSpaceContext* context) -> int
            {
                return static_cast<int>(GetCorners(context).size() / 3);
            };

        interface.m_getNumVerticesOfFace = 
            [](const SMikkTSpaceContext*, int) -> int
            {
                return 3;
            };
    
        interface.m_getPosition = 
            [](const SMikkTSpaceContext* context,
                float output[],
                int face,
                int corner)
            {
                std::copy_n(
                    GetCorner(context, face, corner).Position,
                    3,
                    output);
            };

        interface.m_getNormal = 
            [](const SMikkTSpaceContext* context,
                float output[],
                int face,
                int corner)
            {
                std::copy_n(
                GetCorner(context, face, corner).Normal,
                3,
                output);
            };

        interface.m_getTexCoord = 
            [](const SMikkTSpaceContext* context,
                float output[],
                int face,
                int corner)
            {
                std::copy_n(
                GetCorner(context, face, corner).TexCoord,
                2,
                output);
            };
    
        interface.m_setTSpaceBasic = 
            [](const SMikkTSpaceContext* context,
                const float tangent[],
                float sign,
                int face,
                int corner)
            {
                auto& vertex = GetCorner(context, face, corner);

                std::copy_n(tangent, 3, vertex.Tangent);
                vertex.Tangent[3] = sign;
            };

        SMikkTSpaceContext context{};
        context.m_pInterface = &interface;
        context.m_pUserData = &corners;

        const bool generated = genTangSpaceDefault(&context) != 0;

        ENGINE_CORE_ASSERT(generated, "MikkTSpace failed to generate tangents!");

        using VertexKey = std::pair<uint32_t, std::array<float, 4>>;

        std::map<VertexKey, uint32_t> uniqueVertices;

        MeshData result;
        result.Vertices.reserve(corners.size());
        result.Indices.reserve(corners.size());
    
        for (size_t corner = 0; corner < corners.size(); corner++)
        {
            const Vertex& vertex = corners[corner];

            for (const float value : vertex.Tangent)
            {
                ENGINE_CORE_ASSERT(std::isfinite(value), "MikkTSpace produced an invalid tangent!");
            }

            const VertexKey key {
                mesh.Indices[corner],
                {
                    vertex.Tangent[0],
                    vertex.Tangent[1],
                    vertex.Tangent[2],
                    vertex.Tangent[3]
                }
            };

            const auto existing = uniqueVertices.find(key);

            if (existing != uniqueVertices.end())
            {
                result.Indices.push_back(existing->second);
                continue;
            }

            ENGINE_CORE_ASSERT(
                result.Vertices.size() < std::numeric_limits<uint32_t>::max(), 
                "Tangent generation produced too many vertices!");
            
            const auto index = static_cast<uint32_t>(result.Vertices.size());
            result.Vertices.push_back(vertex);
            result.Indices.push_back(index);
            uniqueVertices.emplace(key, index);
        }

        mesh = std::move(result);
    }
}