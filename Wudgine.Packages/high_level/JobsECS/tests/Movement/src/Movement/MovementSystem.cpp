#pragma once

#include "JobsECS/iJobsBaseSystem.hpp" // Наследуем отсюда
#include "JobsECS/JobSystem.hpp"
#include "MovementJob.hpp"

namespace JobsECS_Tests::Movement {
    class MovementSystem : public JobsECS::iJobsBaseSystem {
    public:
        void OnUpdate(double p_deltaTime, entt::registry& p_registry) override {
            MovementJob job;
            job.p_deltaTime = p_deltaTime;

            // Запланировать задание и обновить зависимость
            Dependency = JobsECS::JobSystem::GetInstance().ScheduleParallel(job, p_registry, Dependency);
        }
    };
}