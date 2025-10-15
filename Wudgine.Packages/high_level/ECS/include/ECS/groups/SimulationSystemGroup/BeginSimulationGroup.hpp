#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "../../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/EndSimulationGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/VariableRateSimulationSystemGroup.hpp"

namespace ECS {
    class VariableRateSimulationSystemGroup;
    class EndSimulationGroup;

class BeginSimulationGroup final : public SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(
                UpdateInGroup<SimulationSystemGroup>,
                UpdateBefore<EndSimulationGroup>,
                UpdateBefore<VariableRateSimulationSystemGroup>
        )

        explicit BeginSimulationGroup() : SystemGroup(typeid(BeginSimulationGroup), "BeginSimulationGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}