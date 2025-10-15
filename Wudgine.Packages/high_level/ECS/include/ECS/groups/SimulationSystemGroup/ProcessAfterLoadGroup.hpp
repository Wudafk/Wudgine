#pragma once

#include "ECS/SystemGroup.hpp"
#include "ECS/SystemDependencyTraits.hpp"

namespace ECS {

    class ProcessAfterLoadGroup final : public SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES()

        explicit ProcessAfterLoadGroup() : SystemGroup(typeid(ProcessAfterLoadGroup), "ProcessAfterLoadGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}