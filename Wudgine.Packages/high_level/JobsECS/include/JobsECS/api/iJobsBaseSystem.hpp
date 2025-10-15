// JobsECS/iJobsBaseSystem.hpp
#pragma once

#include "Jobs/JobHandle.hpp"
#include "ECS/iBaseSystem.hpp"
#include "entt/entity/registry.hpp"

namespace JobsECS {
    class iJobsBaseSystem : public Core::iBaseSystem {
    protected:
        Jobs::JobHandle Dependency;
    public:
        virtual ~iJobsBaseSystem() = default;
        virtual void OnUpdate(double p_deltaTime, entt::registry& p_registry) = 0;
    };
}