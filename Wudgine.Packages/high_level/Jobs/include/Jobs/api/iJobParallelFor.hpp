#pragma once

#include <vector>
#include "Jobs/JobHandle.hpp"
#include "Jobs/AccessTracker.hpp" // Добавляем

namespace Jobs {
    class iJobParallelFor {
    public:
        virtual ~iJobParallelFor() = default;
        virtual void Execute(int p_index) = 0;
        virtual std::vector<JobHandle> GetDependencies() = 0;
        virtual std::vector<AccessInfo> GetAccessInfo() = 0; // <<< Добавляем этот метод
    };
}