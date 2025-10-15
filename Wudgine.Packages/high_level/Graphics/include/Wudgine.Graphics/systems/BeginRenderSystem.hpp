#pragma once

#include "ECS/System/iSystem.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include "Wudgine.Graphics/systemGroups/BeginRenderSystemGroup.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class BeginRenderSystem : public iSystem<Sorting<UpdateInGroup<BeginRenderSystemGroup>>, Filter<>, Constructor<Wudgine::RenderGraph::iRenderGraph>> {
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<BeginRenderSystemGroup>)

        explicit BeginRenderSystem(std::shared_ptr<iRenderGraph> p_render)
                : m_render(
                std::move(p_render)) {}
        // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::BeginRenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

        void Update() {
            _w();

            m_render->Clear();
            _w();

            m_render->BeginFrame();
        }

    private:
        std::shared_ptr<iRenderGraph> m_render;
    };

}
