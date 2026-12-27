#include "ECS/ComponentType.h"

#include <mutex>
#include <typeindex>
#include <unordered_map>

namespace Core::ECS::Detail
{
    ComponentTypeID RegisterType(const std::type_info& type)
    {
        static std::mutex mutex;

        static std::unordered_map<std::type_index, ComponentTypeID> ids;

        std::lock_guard lock{mutex};

        return ids.try_emplace(std::type_index{type}, ids.size()).first->second;
    }
}
