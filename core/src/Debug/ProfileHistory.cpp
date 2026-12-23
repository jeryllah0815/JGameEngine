#include "ProfileHistory.h"

#include <array>
#include <memory>

namespace Core::Profiling
{
    namespace
    {
        constexpr auto MaxFrames = ProfileHistory::MaxFrames;
        constexpr std::size_t MaxEvents = 65536;

        struct Entry
        {
            ProfileFrame Frame;
            std::size_t FirstEvent;
        };

        std::array<Entry, MaxFrames> s_Frames{};    // Stores historical frame data
        std::unique_ptr<ProfileEvent[]> s_Events;   // Shared event storage

        std::size_t s_Oldest = 0;   // Physical position of oldest retained frame
        std::size_t s_Count = 0;    // # of retained frames
        std::size_t s_Write = 0;    // Next available event position
        std::size_t s_Used = 0;     // # of occupied event slots

        const Entry* FindEntry(std::size_t index)
        {
            if (index >= s_Count)
                return nullptr;

            return &s_Frames[(s_Oldest + index) % MaxFrames];
        }
    }

    std::size_t ProfileHistory::GetFrameCount() { return s_Count; }

    const ProfileFrame* ProfileHistory::GetFrame(std::size_t index)
    {
        const auto* entry = FindEntry(index);
        return entry ? &entry->Frame : nullptr;
    }

    const ProfileEvent* ProfileHistory::GetEvent(std::size_t frameIndex, std::size_t eventIndex)
    {
        const auto* entry = FindEntry(frameIndex);

        if (!entry || eventIndex >= entry->Frame.EventCount)
            return nullptr;

        return &s_Events[
            (entry->FirstEvent + eventIndex) % MaxEvents];
    }

    void ProfileHistory::Clear()
    {
        s_Oldest = 0;
        s_Count = 0;
        s_Write = 0;
        s_Used = 0;
    }

    void ProfileHistory::Push(const ProfileFrame& frame, std::span<const ProfileEvent> events)
    {
        if (events.size() != frame.EventCount || events.size() > MaxEvents)
            return;

        if (!s_Events)
            s_Events = std::make_unique<ProfileEvent[]>(MaxEvents);

        while (s_Count == MaxFrames || s_Used + events.size() > MaxEvents)
        {
            s_Used -= s_Frames[s_Oldest].Frame.EventCount;
            s_Oldest = (s_Oldest + 1) % MaxFrames;
            --s_Count;
        }

        const auto frameIndex = (s_Oldest + s_Count) % MaxFrames;

        s_Frames[frameIndex] = { frame, s_Write };

        for (const auto& event : events)
        {
            s_Events[s_Write] = event;
            s_Write = (s_Write + 1) % MaxEvents;
        }

        s_Used += events.size();
        ++s_Count;
    }
}
