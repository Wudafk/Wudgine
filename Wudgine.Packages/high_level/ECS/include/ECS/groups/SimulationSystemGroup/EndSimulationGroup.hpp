#pragma once

#include "ECS/SystemGroup/iSystemGroup.hpp"
#include "../../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"
#include "ECS/groups/SimulationSystemGroup/LateSimulationSystemGroup.hpp"

namespace ECS {

    class EndSimulationGroup final : public SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(
                UpdateInGroup<SimulationSystemGroup>,
                UpdateAfter<LateSimulationSystemGroup>
        )

        explicit EndSimulationGroup() : SystemGroup(typeid(EndSimulationGroup), "EndSimulationGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}