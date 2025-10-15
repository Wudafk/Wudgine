#include "Wudgine.Core.Render.SceneRenderer/SceneRenderer.hpp"

namespace Wudgine::Core::Renderer {
    SceneRenderer::SceneRenderer(iRenderBackend* backend) : m_backend(backend) {}
    void SceneRenderer::Render() {
        // Здесь будет логика отрисовки вашей сцены,
        // которая формирует BackendDrawCall и вызывает
        // m_backend->SubmitDrawCall(...)
    }
}