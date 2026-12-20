#pragma once

#include <string>

#include "Core/base.h"
#include "MeshData.h"

namespace Core::MeshLoader
{
    CORE_API MeshData LoadOBJ(const std::string& filepath);
}
