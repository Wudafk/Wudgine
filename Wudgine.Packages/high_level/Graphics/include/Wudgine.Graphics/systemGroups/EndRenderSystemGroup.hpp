#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include "RenderSystemGroup.hpp"

namespace Wudgine::Graphics {

    class EndRenderSystemGroup final : public ECS::SystemGroup {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<RenderSystemGroup>)

        explicit EndRenderSystemGroup() : SystemGroup(typeid(EndRenderSystemGroup), "EndRenderSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}
