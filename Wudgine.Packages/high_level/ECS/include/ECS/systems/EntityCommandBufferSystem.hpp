#pragma once

#include "../System/SystemDependencyTraits.hpp"
#include "ECS/System/iSystem.hpp"
#include "../Entity/EntityCommandBuffer.hpp"
//#include "ECS/SystemState.hpp"
#include "DI/ConstructorArgs.hpp"
#include "ECS/groups.hpp"
//#include "ECS/groups/SimulationSystemGroup/EndSimulationGroup.hpp"
#include <entt/entt.hpp>

namespace ECS {

    class EndSimulationGroup;
    class SystemState;

    class EntityCommandBufferSystem : public iSystem<Sorting<UpdateInGroup<EndSimulationGroup>>, Filter<>> {
    private:
        EntityCommandBuffer _ecb;
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<EndSimulationGroup>)
        // CONSTRUCTOR_ARGS_NEW(ECS::EntityCommandBufferSystem);

        explicit EntityCommandBufferSystem() : iSystem() {}

        void Update(double deltaTime, const SystemState& p_state);

        EntityCommandBuffer& getCommandBuffer() {
            return _ecb;
        }
    };

}

