#include "ProfileRecorder.h"

#include <array>
#include <chrono>
#include <deque>
#include <mutex>
#include <string>
#include <unordered_map>

#include "Debug/Logger.h" //temp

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

        using Clock = std::chrono::steady_clock;
        constexpr std::uint32_t MaxEvents = 4096;

        struct Recording
        {
            std::array<ProfileEvent, MaxEvents> Events{};
            ProfileFrame Frame{};

            Clock::time_point Start{};

            std::uint32_t Current = NoParent;
        };

        Recording s_Recording;
        thread_local Recording* s_Active = nullptr;
        std::uint64_t ElapsedNs(Clock::time_point start)
        {
            return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now() - start).count();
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

    void ProfileRecorder::BeginFrame()
    {
        auto& r = s_Recording;

        r.Frame = ProfileFrame{r.Frame.FrameNumber + 1};
        r.Current = NoParent;
        r.Start = Clock::now();

        s_Active = &r;
    }

    void ProfileRecorder::EndFrame()
    {
        if (!s_Active)
            return;

        auto& r = *s_Active;
        s_Active = nullptr;

        if(r.Current != NoParent) // Scope not closed properly
            return; // Discard improper recording

        r.Frame.DurationNs = ElapsedNs(r.Start);

        ENGINE_LOG_INFO(
            "Frame {} | Duration: {:.3f} ms | Events: {} | Dropped: {}",
            r.Frame.FrameNumber,
            r.Frame.DurationNs / 1'000'000.0,
            r.Frame.EventCount,
            r.Frame.DroppedEventCount);


        for (std::uint32_t i = 0; i < r.Frame.EventCount; ++i)
        {
            const auto& event = r.Events[i];

            ENGINE_LOG_INFO(
                "[{}] {} | Duration: {:.3f} ms | Parent: {}",
                i,
                GetScopeName(event.Scope),
                event.DurationNs / 1'000'000.0,
                event.ParentIndex);
        }
    }

    void ProfileRecorder::CancelFrame()
    {
        s_Active = nullptr;
    }

    std::uint32_t ProfileRecorder::BeginScope(ScopeID id)
    {
        if (!s_Active)
            return NoParent;

        auto& r = *s_Active;

        if (r.Frame.EventCount >= MaxEvents)
        {
            ++r.Frame.DroppedEventCount;
            return NoParent;
        }

        const auto index = r.Frame.EventCount++;

        r.Events[index] = {
            ElapsedNs(r.Start),
            0,
            id,
            r.Current
        };

        r.Current = index;

        return index;
    }

    void ProfileRecorder::EndScope(std::uint32_t index)
    {
        if (!s_Active || index == NoParent)
            return;

        auto& r = *s_Active;

        if (index != r.Current)
        {
            CancelFrame();
            return;
        }

        auto& event = r.Events[index];
        event.DurationNs = ElapsedNs(r.Start) - event.StartNs;

        r.Current = event.ParentIndex;
    }
}
