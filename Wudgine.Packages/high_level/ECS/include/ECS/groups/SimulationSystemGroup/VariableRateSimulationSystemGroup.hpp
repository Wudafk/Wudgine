#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "../../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/BeginSimulationGroup.hpp"

namespace ECS {
    class BeginSimulationGroup;

    class VariableRateSimulationSystemGroup final : public SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(
        // Группа находится внутри SimulationSystemGroup
                UpdateInGroup<SimulationSystemGroup>,
        // И запускается после BeginSimulationGroup
                UpdateAfter<BeginSimulationGroup>
        )

        explicit VariableRateSimulationSystemGroup() : SystemGroup(typeid(VariableRateSimulationSystemGroup), "VariableRateSimulationSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}