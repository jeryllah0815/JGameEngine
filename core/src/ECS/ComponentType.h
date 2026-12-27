#pragma once

#include <cstddef>
#include <type_traits>
#include <typeinfo>

#include "Core/Export.h"

namespace Core::ECS
{
    using ComponentTypeID = std::size_t;

    namespace Detail
    {
#ifndef JGE_ECS_STANDALONE
        CORE_API
#endif
        ComponentTypeID RegisterType(const std::type_info& type);
    }

    template<typename T>
    ComponentTypeID GetComponentTypeID()
    {
        static_assert(std::is_same_v<T, std::remove_cvref_t<T>>,
            "Use a plain component type.");

        static const auto id = Detail::RegisterType(typeid(T));

        return id;
    }
}
