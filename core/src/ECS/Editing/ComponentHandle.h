#pragma once

#include <memory>

#include "ECS/Detail/EditEntry.h"
#include "ECS/Utility/ComponentAccess.h"

namespace Core::ECS
{
    class EditContext;

    // Temporary access through an EditContext.
    //
    // Committed components are resolved through the registry on access,
    // allowing their storage address to change.
    //
    // Handles expire when their entry is removed, their entity is queued
    // for destruction, their context is destroyed, or playback is allowed.
    //
    // Playback rejected during registry iteration preserves handles.
    //
    // Returned pointers and references are borrowed. Do not retain them
    // across operations that move storage or invalidate the handle.
    //
    // The registry must outlive the context and all valid handles.
    // Access follows the ECS single-threaded execution contract.
    //
    // Structural edits during an edit phase should go through the same
    // EditContext so that handle invalidation is tracked.
    //
    // Direct registry removal and re-addition, or edits through another
    // context, can make a handle resolve a replacement component.
    template<typename T>
    class ComponentHandle
    {
        friend class EditContext;

    public:
        ComponentHandle() = default;

        [[nodiscard]]
        T* Get() const
        {
            auto entry = m_Entry.lock();
            return entry ? entry->Resolve() : nullptr;
        }

        [[nodiscard]]
        bool IsValid() const
        {
            return Get() != nullptr;
        }

        explicit operator bool() const
        {
            return IsValid();
        }

        T* operator->() const
        {
            return Utility::RequireComponent(Get());
        }

        T& operator*() const
        {
            return *operator->();
        }

    private:
        explicit ComponentHandle(
            const std::shared_ptr<Detail::EditEntry<T>>& entry)
            : m_Entry(entry)
        {
        }

        std::weak_ptr<Detail::EditEntry<T>> m_Entry;
    };
}
