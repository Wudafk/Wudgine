// JobsECS/JobSystem.hpp
#pragma once

#include "Jobs/JobSystem.hpp"
#include "JobsECS/iJobEntity.hpp"
#include "entt/entity/registry.hpp"
#include <memory>

namespace JobsECS {
    class JobSystem {
    public:
        static JobSystem& GetInstance();

        Jobs::JobHandle Schedule(std::unique_ptr<iJobEntity> p_job, entt::registry& p_registry, const Jobs::JobHandle& p_inputDependency = Jobs::JobHandle());

        // ... другие методы для iJobParallelForEntity и т.д.
    private:
        JobSystem() = default;
        ~JobSystem() = default;
        JobSystem(const JobSystem&) = delete;
        JobSystem& operator=(const JobSystem&) = delete;
    };
}