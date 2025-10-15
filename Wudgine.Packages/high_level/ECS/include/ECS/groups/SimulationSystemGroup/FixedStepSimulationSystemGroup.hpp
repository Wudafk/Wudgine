#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "../../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/VariableRateSimulationSystemGroup.hpp"

namespace ECS {

    class FixedStepSimulationSystemGroup final : public SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(
                UpdateInGroup<SimulationSystemGroup>,
                UpdateAfter<VariableRateSimulationSystemGroup>
        )

        explicit FixedStepSimulationSystemGroup() : SystemGroup(typeid(FixedStepSimulationSystemGroup), "FixedStepSimulationSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}