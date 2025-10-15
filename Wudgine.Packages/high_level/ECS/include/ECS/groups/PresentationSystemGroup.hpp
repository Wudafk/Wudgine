#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"

namespace ECS {
    class SimulationSystemGroup;

    class PresentationSystemGroup final : public iSystemGroup<
            Sorting<UpdateAfter<SimulationSystemGroup>>
        > {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        // SYSTEM_DEPENDENCIES(
        //         UpdateAfter<SimulationSystemGroup>
        // )

        explicit PresentationSystemGroup() : iSystemGroup(typeid(PresentationSystemGroup), "PresentationSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}