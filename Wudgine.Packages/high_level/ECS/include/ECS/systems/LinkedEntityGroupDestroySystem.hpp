#pragma once

#include "../Entity/Entity.hpp"
#include "ECS/System/iSystem.hpp"
#include "../System/SystemDependencyTraits.hpp"
#include "ECS/systems/EntityCommandBufferSystem.hpp"
#include "Debug/Debug.hpp"
#include "ECS/components/LinkedEntityGroup.hpp"

namespace ECS {
    class LinkedEntityGroupDestroySystem final
            : public iSystem<Sorting<UpdateInGroup<LateSimulationSystemGroup>>, Filter<With<LinkedEntityGroup>, Tag<OnDestroyTag>>> // Указываем только теги!
    {
    private:
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<LateSimulationSystemGroup>)

        std::string getName() override {
            return "LinkedEntityGroupDestroySystem";
        }

        // explicit LinkedEntityGroupDestroySystem() : iSystem() {}

        void Update(double deltaTime, const SystemState &p_systemState, Entity entity, LinkedEntityGroup &p_LinkedEntityGroup) {//, ) {
            auto &commandBuffer = p_systemState.entityCommandBufferSystem.getCommandBuffer();

            auto &group = p_LinkedEntityGroup;
            for (auto linked_entity: group.entities) {
                commandBuffer.destroyEntity(linked_entity);

            }

            commandBuffer.destroyEntity(entity);
        }
    };
}
