#pragma once

namespace Core
{
    struct Vertex
    {
        float Position[3];
        float Color[3];
        float TexCoord[2];
        float Normal[3]{0.0f, 0.0f, 0.0f};

        float Tangent[4]{1.0f, 0.0f, 0.0f, 1.0f};
    };
}
