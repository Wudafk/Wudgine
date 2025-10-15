#pragma once

#include "ECS/System/iSystem.hpp"
#include "../../../../ECS/include/ECS/Entity/Entity.hpp"

namespace Gameplay {
    class MovementSystem : public ECS::iSystem<> {
    public:
        MovementSystem() = default;

        void Update(double deltaTime, ECS::Entity qwe);
    };
}

