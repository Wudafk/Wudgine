#include "ECS/systems/EntityCommandBufferSystem.hpp"
#include "../../../include/ECS/System/SystemState.hpp"

namespace ECS {
    void EntityCommandBufferSystem::Update(double deltaTime, const SystemState &p_state) {
//        DEBUG::Log("EntityCommandBufferSystem Update");
        _ecb.playback(p_state.entityManager);
    }

}