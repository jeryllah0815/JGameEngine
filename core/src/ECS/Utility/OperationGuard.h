#pragma once

namespace Core::ECS::Utility
{
    class OperationGuard
    {
    public:
        explicit OperationGuard(bool& active) noexcept
            : m_Active(active)
        {
            m_Active = true;
        }

        ~OperationGuard() noexcept
        {
            m_Active = false;
        }

        OperationGuard(const OperationGuard&) = delete;
        OperationGuard& operator=(const OperationGuard&) = delete;

    private:
        bool& m_Active;
    };
}
