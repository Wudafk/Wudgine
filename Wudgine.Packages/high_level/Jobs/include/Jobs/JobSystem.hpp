#pragma once

#include <vector>
#include <memory>
#include "Jobs/api/iJob.hpp"
#include "Jobs/api/iJobParallelFor.hpp"
#include "Jobs/JobHandle.hpp"

namespace Jobs {
    class JobSystem {
    public:
        static JobSystem& GetInstance();
        ~JobSystem();

        JobHandle Schedule(std::unique_ptr<iJob> p_job, const JobHandle& p_dependsOn = JobHandle());
        JobHandle Schedule(std::unique_ptr<iJobParallelFor> p_job, int p_iterations, const JobHandle& p_dependsOn = JobHandle());
        JobHandle Schedule(iJob& p_job, const JobHandle& p_dependsOn = JobHandle()); // Добавлено

        void Complete(const JobHandle& p_jobHandle);
        static void Complete(const std::vector<JobHandle>& p_jobHandles);
        void CompleteAllJobs();

    private:
        JobSystem();
        JobSystem(const JobSystem&) = delete;
        JobSystem& operator=(const JobSystem&) = delete;

        class Impl;
        std::unique_ptr<Impl> _pimpl;
    };
}