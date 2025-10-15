#pragma once

#include "ECS/iBaseSystem.hpp"
#include "entt/entity/entity.hpp"

namespace Physics {
    class PhysicalSystem : public Core::iBaseSystem {
    public:
        PhysicalSystem() = default;

        void Update(double p_deltaTime);
        // void Update(double p_deltaTime, entt::entity p_entity, VelocityComponent& p_velocity);
    };
}

