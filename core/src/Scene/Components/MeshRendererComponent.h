#pragma once

namespace Core
{
    class Material;
    class Mesh;

    struct MeshRendererComponent
    {
        const Mesh* Geometry = nullptr;
        const Material* Surface = nullptr;
    };
}
