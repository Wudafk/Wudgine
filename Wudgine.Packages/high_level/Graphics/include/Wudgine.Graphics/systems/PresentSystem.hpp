#pragma once
#include "EndRenderSystem.hpp"
#include "ECS/System/iSystem.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::RenderGraph;

    // Эта система запускается ПОСЛЕ EndRenderSystem
    class PresentSystem : public iSystem<
        Sorting<UpdateInGroup<EndRenderSystemGroup>, UpdateAfter<EndRenderSystem>>,
        Filter<>, // Без фильтра, запускается 1 раз (или используйте Filter<Tag<World>>)
        Constructor<Wudgine::RenderGraph::iRenderGraph>
    > {
    public:
        explicit PresentSystem(std::shared_ptr<iRenderGraph> p_render)
                : m_render(std::move(p_render)) {}

        void Update() {
            // Завершаем кадр и показываем изображение
            m_render->Present();
        }

    private:
        std::shared_ptr<iRenderGraph> m_render;
    };
}