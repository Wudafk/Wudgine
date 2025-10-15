#pragma once

#include "ECS/SystemGroup/iSystemGroup.hpp"
#include "../System/SystemDependencyTraits.hpp"
#include "ECS/groups/InitializationSystemGroup.hpp"
#include "ECS/groups/PresentationSystemGroup.hpp"

namespace ECS {
    class InitializationSystemGroup;
    class PresentationSystemGroup;

    class SimulationSystemGroup final : public iSystemGroup<
            Sorting<UpdateAfter<InitializationSystemGroup>, UpdateBefore<PresentationSystemGroup>>
        > {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        // SYSTEM_DEPENDENCIES(
        //         UpdateAfter<InitializationSystemGroup>,
        //         UpdateBefore<PresentationSystemGroup>
        // )
        explicit SimulationSystemGroup() : iSystemGroup(typeid(SimulationSystemGroup), "SimulationSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}