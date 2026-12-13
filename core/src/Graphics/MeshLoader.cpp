#include "pch.h"
#include "MeshLoader.h"

#include <cstddef>
#include <format>
#include <functional>
#include <limits>
#include <unordered_map>

#include <tiny_obj_loader.h>

namespace
{
    struct VertexKey
    {
        int Position;
        int TexCoord;

        bool operator==(const VertexKey&) const = default;
    };

    // Custome hasher utilising classic Boost hash_combine pattern
    // Hex value derived from the golden ratio
    struct VertexKeyHash
    {
        size_t operator()(const VertexKey& key) const noexcept
        {
            const auto position = std::hash<int>{}(key.Position);
            const auto texCoord = std::hash<int>{}(key.TexCoord);
            return position ^ (
                texCoord + 0x9e3779b9u +
                (position << 6u) +
                (position >> 2u));
        }
    };
}


namespace Core::MeshLoader
{
    MeshData LoadOBJ(const std::string& filepath)
    {
        tinyobj::ObjReaderConfig config{};
        config.triangulate = true;

        tinyobj::ObjReader reader;

        const bool loaded = reader.ParseFromFile(filepath, config);

        ENGINE_CORE_ASSERT(
            loaded,
            std::format(
                "Failed to load OBJ '{}': {}",
                filepath,
                reader.Error()));

        if (!reader.Warning().empty())
            ENGINE_LOG_WARN("OBJ '{}': {}", filepath, reader.Warning());

        const auto& attributes = reader.GetAttrib();

        MeshData mesh;

        std::unordered_map<VertexKey, uint32_t, VertexKeyHash> uniqueVertices;

        for (const auto& shape : reader.GetShapes())
        {
            for (const auto faceSize : shape.mesh.num_face_vertices)
                ENGINE_CORE_ASSERT(faceSize == 3, "OBJ triangulation failed!");

            for (const auto& index : shape.mesh.indices)
            {
                const VertexKey key{index.vertex_index, index.texcoord_index};

                const auto existing = uniqueVertices.find(key);

                if (existing != uniqueVertices.end())
                {
                    mesh.Indices.push_back(existing->second);
                    continue;
                }

                ENGINE_CORE_ASSERT(
                    index.vertex_index >= 0 &&
                    static_cast<std::size_t>(index.vertex_index) < attributes.vertices.size() / 3,
                    "OBJ contains an invalid position index!");

                const auto position = static_cast<std::size_t>(index.vertex_index) * 3;

                Vertex vertex{
                    {
                        static_cast<float>(attributes.vertices[position]),
                        static_cast<float>(attributes.vertices[position + 1]),
                        static_cast<float>(attributes.vertices[position + 2])
                    },
                    {1.0f, 1.0f, 1.0f},
                    {0.0f, 0.0f}
                };

                if (index.texcoord_index >= 0)
                {
                    ENGINE_CORE_ASSERT(
                        static_cast<size_t>(index.texcoord_index) < attributes.texcoords.size() / 2,
                        "OBJ contains an invalid texture-coordinate index!");

                    const auto uv = static_cast<size_t>(index.texcoord_index) * 2;

                    vertex.TexCoord[0] = static_cast<float>(attributes.texcoords[uv]);

                    vertex.TexCoord[1] = 1.0f - static_cast<float>(attributes.texcoords[uv + 1]);
                }

                ENGINE_CORE_ASSERT(
                    mesh.Vertices.size() < std::numeric_limits<uint32_t>::max(),
                    "OBJ has too many vertices!");

                const auto vertexIndex = static_cast<uint32_t>(mesh.Vertices.size());

                mesh.Vertices.push_back(vertex);
                uniqueVertices.emplace(key, vertexIndex);
                mesh.Indices.push_back(vertexIndex);
            }
        }

        ENGINE_CORE_ASSERT(!mesh.Indices.empty(), "OBJ contains no triangles!");

        return mesh;
    }
}