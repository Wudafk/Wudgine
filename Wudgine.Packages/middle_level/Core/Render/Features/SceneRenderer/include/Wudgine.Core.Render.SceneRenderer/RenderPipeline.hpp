// SceneRenderer.hpp
#pragma once
#include "Backend/iRenderBackend.hpp"

namespace Wudgine::Core::Renderer {
    class RenderPipeline {
    public:
        RenderPipeline(iRenderBackend* backend);
        void Render();
    private:
        iRenderBackend* m_backend;
    };
}
