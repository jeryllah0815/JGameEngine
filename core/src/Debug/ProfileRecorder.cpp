#include "ProfileRecorder.h"

#include <deque>
#include <mutex>
#include <string>
#include <unordered_map>

namespace Core::Profiling
{
    namespace
    {
        struct ScopeRegistry
        {
            std::deque<std::string> Names;
            std::unordered_map<std::string_view, ScopeID> LookupMap;
            std::mutex Mutex;
        };

        ScopeRegistry& GetRegistry()
        {
            static ScopeRegistry registry;
            return registry;
        }
    }

    ScopeID ProfileRecorder::RegisterScope(std::string_view name)
    {
        auto& registry = GetRegistry();
        std::scoped_lock lock(registry.Mutex);

        const auto it = registry.LookupMap.find(name);

        if (it != registry.LookupMap.end())
            return it->second;

        const ScopeID id = static_cast<ScopeID>(registry.Names.size());
        const auto& storedName = registry.Names.emplace_back(name);

        registry.LookupMap.emplace(storedName, id);

        return id;
    }

    std::string_view ProfileRecorder::GetScopeName(ScopeID id)
    {
        auto& registry = GetRegistry();
        std::scoped_lock lock(registry.Mutex);

        if (id >= registry.Names.size())
            return "Unknown";

        return registry.Names[id];
    }
}
