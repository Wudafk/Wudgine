#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "../../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/FixedStepSimulationSystemGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/EndSimulationGroup.hpp"

namespace ECS {

    class EndSimulationGroup;

    class LateSimulationSystemGroup final : public SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(
                UpdateInGroup<SimulationSystemGroup>,
                UpdateAfter<FixedStepSimulationSystemGroup>,
                UpdateBefore<EndSimulationGroup>
        )

        explicit LateSimulationSystemGroup() : SystemGroup(typeid(LateSimulationSystemGroup), "LateSimulationSystemGroup") {}
    };

}