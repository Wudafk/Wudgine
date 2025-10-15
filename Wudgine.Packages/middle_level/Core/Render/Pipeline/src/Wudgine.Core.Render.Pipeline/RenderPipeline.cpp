
// RenderPipeline.cpp
#include "RenderPipeline.hpp"
namespace Wudgine::Core::Renderer {
    RenderPipeline::RenderPipeline(iRenderBackend* backend, SceneRenderer* sceneRenderer, UltralightGPUDriver* uiRenderer)
        : m_backend(backend), m_sceneRenderer(sceneRenderer), m_uiRenderer(uiRenderer) {}

    void RenderPipeline::RenderFrame() {
        m_backend->BeginFrame();

        // 1. Рендерим основную сцену
        m_sceneRenderer->Render();

        // 2. Рендерим UI
        // m_uiRenderer->Render(); // Ultralight рендеринг будет здесь

        m_backend->EndFrame();
    }
}