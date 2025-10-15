#pragma once

#include "ECS/System/iSystem.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class EndRenderSystem : public iSystem<Sorting<UpdateInGroup<EndRenderSystemGroup>>, Filter<With<Camera>>, Constructor<Wudgine::RenderGraph::iRenderGraph>> {
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<EndRenderSystemGroup>)

        explicit EndRenderSystem(
            // std::shared_ptr<iRenderer> p_renderer,
            std::shared_ptr<iRenderGraph> p_render)
                :
        // m_renderer(std::move(p_renderer)),
        m_render(std::move(p_render)) {}
        // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::EndRenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, ECS::Camera camera) {
            _w();

            // _w(m_render->CompileAndExecute(m_renderer, camera));
            _w(m_render->RenderFrame(camera));
        }

    private:
        // std::shared_ptr<iRenderer> m_renderer;
        std::shared_ptr<iRenderGraph> m_render;
    };

}
