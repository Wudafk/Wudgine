#pragma once

#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp" // Включаем нашу новую структуру
#include "Wudgine.Render/UIRenderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include "Wudgine.Graphics/systemGroups//DrawRenderSystemGroup.hpp"
#include "RenderSystem.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class UIRenderSystem : public iSystem<Sorting<UpdateInGroup<DrawRenderSystemGroup>, UpdateAfter<RenderSystem>>, Filter<With<UIRenderable>>, Constructor<Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph>> {
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<DrawRenderSystemGroup>, UpdateAfter<RenderSystem>)

        UIRenderSystem(std::shared_ptr<iRenderer> p_renderer, std::shared_ptr<iRenderGraph> p_renderGraph) : m_renderer(
                std::move(p_renderer)), m_renderGraph(std::move(p_renderGraph)) {}
        // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::UIRenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, const UIRenderable &renderable) {
            m_renderGraph->Submit(renderable);
        }

    private:
        std::shared_ptr<iRenderer> m_renderer;
        std::shared_ptr<iRenderGraph> m_renderGraph;
    };

}

