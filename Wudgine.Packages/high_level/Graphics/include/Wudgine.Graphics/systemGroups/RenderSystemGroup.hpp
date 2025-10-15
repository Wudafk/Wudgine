#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>

namespace Wudgine::Graphics {

    class RenderSystemGroup final : public ECS::SystemGroup {
    public:
//    SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>)

        explicit RenderSystemGroup() : SystemGroup(typeid(RenderSystemGroup), "RenderSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}
