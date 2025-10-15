#pragma once

#include "ECS/SystemGroup/iSystemGroup.hpp"
#include "../System/SystemDependencyTraits.hpp"
#include "ECS/groups/SimulationSystemGroup.hpp"

namespace ECS {
    class SystemGroup;
    class SimulationSystemGroup;

    class InitializationSystemGroup final : public iSystemGroup<
            Sorting<UpdateBefore<SimulationSystemGroup>>
        > {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        // SYSTEM_DEPENDENCIES(
        //         UpdateBefore<SimulationSystemGroup>
        // )

        explicit InitializationSystemGroup() : iSystemGroup(typeid(InitializationSystemGroup), "InitializationSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}