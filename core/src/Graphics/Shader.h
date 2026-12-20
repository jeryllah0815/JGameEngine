#pragma once
#include <string>

namespace Core
{
    class Shader
    {
    public:
        virtual ~Shader() = default;

        virtual const std::string& GetName() const = 0;
    };
}
