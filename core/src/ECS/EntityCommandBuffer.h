#pragma once

#include <cassert>
#include <cstdlib>
#include <cstddef>
#include <functional>
#include <memory>
#include <utility>
#include <vector>

#include "ECS/Entity.h"
#include "ECS/Registry.h"
#include "ECS/OperationGuard.h"

namespace Core::ECS
{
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
        bool IsValid() const noexcept { return !m_Value.expired(); }
        explicit operator bool() const noexcept { return IsValid(); }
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
    : m_Value(value) { }
    private:
        std::weak_ptr<T> m_Value;
    };

    // Records structural changes for a borrowed Registry.
    // The Registry must outlive this buffer.
    //
    // Owns queued commands and their pending component payloads.
    // Recursive recording and playback are rejected.
    // Commands recorded during playback belong to the next batch.
    class EntityCommandBuffer
    {
    using Command = std::move_only_function<bool(Registry&)>;
    public:
        explicit EntityCommandBuffer(Registry& registry)
            : m_Registry(registry)
        {
        }

        ~EntityCommandBuffer()
        {
            m_IsRecording = true;
            m_IsPlaying = true;

            m_Pending.clear();
            m_Playing.clear();
        }

        void DestroyEntity(Entity entity)
        {
            if (m_IsRecording)
                return;

            Detail::OperationGuard guard{m_IsRecording};

            m_Pending.emplace_back(
                [entity](Registry& registry)
                {
                    return registry.DestroyEntity(entity);
                }
            );
        }

        template<typename T>
        DeferredComponent<T> AddComponent(Entity entity, T component)
        {
            if (m_IsRecording)
                return {};

            Detail::OperationGuard guard{m_IsRecording};

            auto value = std::make_shared<T>(std::move(component));
            DeferredComponent<T> handle{value};
            m_Pending.emplace_back(
                [entity, value = std::move(value)]
                (Registry& registry)
                {
                    return registry.EmplaceComponent<T>(entity, std::move(*value)) != nullptr;
                }
            );
            return handle;
        }

        template<typename T>
        [[nodiscard]] DeferredComponent<T> AddComponent(Entity entity)
        {
            return AddComponent<T>(entity, T{});
        }

        template<typename T>
        void RemoveComponent(Entity entity)
        {
            if (m_IsRecording)
                return;

            Detail::OperationGuard guard{m_IsRecording};

            m_Pending.emplace_back(
                [entity](Registry& registry)
                {
                    return registry.RemoveComponent<T>(entity);
                }
            );
        }

        template<typename... Components>
        void CreateEntity(Components... components)
        {
            if (m_IsRecording)
                return;

            Detail::OperationGuard guard{m_IsRecording};

            m_Pending.emplace_back(
                [... values = std::move(components)]
                (Registry& registry) mutable
                {
                    const Entity entity = registry.CreateEntity();

                    if (entity == Entity{})
                        return false;

                    try
                    {
                        if (((registry.EmplaceComponent<Components>(
                                entity,
                                std::move(values)) != nullptr) && ...))
                        {
                            return true;
                        }
                    }
                    catch(...)
                    {
                        registry.DestroyEntity(entity);
                        throw;
                    }

                    registry.DestroyEntity(entity);

                    return false;
                }
            );
        }

        [[nodiscard]]
        bool Reserve(std::size_t commandCount)
        {
            if (m_IsRecording || m_IsPlaying)
                return false;

            Detail::OperationGuard guard{m_IsRecording};

            m_Pending.reserve(commandCount);
            m_Playing.reserve(commandCount);
            return true;
        }

        std::size_t PendingCount() const noexcept
        {
            return m_Pending.size();
        }

        [[nodiscard]]
        bool CanPlayback() const noexcept
        {
            return m_Registry.CanModifyStructure()
                && !m_IsRecording
                && !m_IsPlaying;
        }

        std::size_t Playback()
        {
            if (!CanPlayback() ||m_Pending.empty())
                return 0;

            Detail::OperationGuard guard{m_IsPlaying};

            m_Playing.swap(m_Pending);

            std::size_t applied = 0;

            try
            {
                for (auto& command : m_Playing)
                {
                    if (command(m_Registry))
                        ++applied;
                }
            }
            catch(...)
            {
                m_Playing.clear();
                throw;
            }

            m_Playing.clear();

            return applied;
        }

        EntityCommandBuffer(const EntityCommandBuffer&) = delete;
        EntityCommandBuffer& operator=(const EntityCommandBuffer&) = delete;
        EntityCommandBuffer(EntityCommandBuffer&&) = delete;
        EntityCommandBuffer& operator=(EntityCommandBuffer&&) = delete;
    private:
        Registry& m_Registry;

        std::vector<Command> m_Pending;
        std::vector<Command> m_Playing;

        bool m_IsRecording = false;
        bool m_IsPlaying = false;
    };
}
