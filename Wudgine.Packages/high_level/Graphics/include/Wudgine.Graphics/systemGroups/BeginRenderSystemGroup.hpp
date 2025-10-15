#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include "RenderSystemGroup.hpp"

namespace Wudgine::Graphics {

    class BeginRenderSystemGroup final : public ECS::SystemGroup {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<RenderSystemGroup>)

        explicit BeginRenderSystemGroup() : SystemGroup(typeid(BeginRenderSystemGroup), "BeginRenderSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}
