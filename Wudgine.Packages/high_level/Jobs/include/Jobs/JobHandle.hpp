#pragma once

#include <cstdint>
#include <vector>

namespace Jobs {
    class JobSystem;
    class AccessTracker;

    class JobHandle {
        friend class JobSystem;
        friend class AccessTracker;
    public:
        JobHandle() = default;
        explicit JobHandle(uint64_t p_jobId) : _jobId(p_jobId) {}
        void Complete() const;
        static JobHandle CombineDependencies(const std::vector<JobHandle>& p_dependencies);
    private:
        uint64_t _jobId = 0;
    };
}