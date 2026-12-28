#pragma once

#include <cassert>
#include <cstdlib>
#include <memory>

namespace Core::ECS
{
    class EntityCommandBuffer;

    // Temporary access to a component payload owned by the command buffer.
    //
    // Get() returns nullptr after the payload expires.
    // Dereferencing requires a valid handle.
    //
    // Returned pointers and references are borrowed. Do not retain them
    // across playback or command-buffer destruction.
    //
    // Access follows the ECS single-threaded execution contract.
    template<typename T>
    class DeferredComponent
    {
        friend class EntityCommandBuffer;

    public:
        DeferredComponent() = default;

        T* Get() const noexcept
        {
            auto value = m_Value.lock();
            return value.get();
        }

        bool IsValid() const noexcept
        {
            return !m_Value.expired();
        }

        explicit operator bool() const noexcept
        {
            return IsValid();
        }

        T* operator->() const
        {
            T* value = Get();

            assert(value && "Accessing an invalid deferred component handle");

            if (!value)
                std::abort();

            return value;
        }

        T& operator*() const
        {
            return *operator->();
        }

    private:
        explicit DeferredComponent(const std::shared_ptr<T>& value)
            : m_Value(value)
        {
        }

        std::weak_ptr<T> m_Value;
    };
}
