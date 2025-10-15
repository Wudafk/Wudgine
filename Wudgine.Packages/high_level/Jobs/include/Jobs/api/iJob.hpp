#pragma once

#include <vector>
#include "Jobs/JobHandle.hpp"
#include "Jobs/AccessTracker.hpp" // Добавляем

namespace Jobs {
    class iJob {
    public:
        virtual ~iJob() = default;
        virtual void Execute() = 0;
        virtual std::vector<JobHandle> GetDependencies() = 0;
        virtual std::vector<AccessInfo> GetAccessInfo() = 0; // <<< Добавляем этот метод
    };
}