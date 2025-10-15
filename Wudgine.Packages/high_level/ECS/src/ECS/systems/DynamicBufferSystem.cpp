#include "ECS/systems/DynamicBufferSystem.hpp"
#include "../../../include/ECS/System/SystemState.hpp"

namespace ECS {
    void DynamicBufferSystem::Update(double deltaTime, const SystemState &p_systemState) {
        for (const auto& command : _commandBuffer) {
            // Обратите внимание, что registry передается в каждую команду
            command.command(p_systemState.entityManager);
        }
        _commandBuffer.clear();
    }

}