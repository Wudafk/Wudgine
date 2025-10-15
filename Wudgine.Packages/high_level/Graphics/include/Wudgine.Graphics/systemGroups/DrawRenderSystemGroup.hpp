#pragma once

#include "ECS/SystemGroup/SystemGroup.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include "RenderSystemGroup.hpp"
#include "BeginRenderSystemGroup.hpp"
#include "EndRenderSystemGroup.hpp"

namespace Wudgine::Graphics {

    class DrawRenderSystemGroup final : public ECS::SystemGroup {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<RenderSystemGroup>, UpdateAfter<BeginRenderSystemGroup>, UpdateBefore<EndRenderSystemGroup>)

        explicit DrawRenderSystemGroup() : SystemGroup(typeid(DrawRenderSystemGroup), "DrawRenderSystemGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

}
