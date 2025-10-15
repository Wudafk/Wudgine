#pragma once
#include "Backend/iRenderBackend.hpp"
#include "SceneRenderer.hpp"
#include "Ultralight/UltralightGPUDriver.hpp"

namespace Wudgine::Core::Renderer {
    class RenderPipeline {
    public:
        RenderPipeline(iRenderBackend* backend, SceneRenderer* sceneRenderer, UltralightGPUDriver* uiRenderer);
        void RenderFrame();
    private:
        iRenderBackend* m_backend;
        SceneRenderer* m_sceneRenderer;
        UltralightGPUDriver* m_uiRenderer;
    };
}