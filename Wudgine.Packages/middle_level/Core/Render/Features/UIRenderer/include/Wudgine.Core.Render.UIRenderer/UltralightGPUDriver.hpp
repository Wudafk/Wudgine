#pragma once

#include "Ultralight/platform/GPUDriver.h"
#include "RenderBackendWebGPU.h"
#include <atomic>
#include <memory>
#include <vector>

namespace Wudgine::Core::Renderer::UltralightGPUDriver {
    using namespace ultralight;

    class UltralightGPUDriverWebGPU : public GPUDriver {
    public:
        UltralightGPUDriverWebGPU(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat swapChainFormat);
        virtual ~UltralightGPUDriverWebGPU() = default;

        // Метод, вызываемый извне для рендеринга в целевой TextureView (например, от SwapChain)
        void Render(WGPUTextureView targetView);

        // *** Реализация интерфейса GPUDriver ***
        void BeginSynchronize() override;
        void EndSynchronize() override;

        uint32_t NextTextureId() override;
        void CreateTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap) override;
        void UpdateTexture(uint32_t texture_id, RefPtr<Bitmap> bitmap) override;
        void DestroyTexture(uint32_t texture_id) override;

        uint32_t NextRenderBufferId() override;
        void CreateRenderBuffer(uint32_t render_buffer_id, const RenderBuffer& buffer) override;
        void DestroyRenderBuffer(uint32_t render_buffer_id) override;

        uint32_t NextGeometryId() override;
        void CreateGeometry(uint32_t geometry_id, const VertexBuffer& vertices, const IndexBuffer& indices) override;
        void UpdateGeometry(uint32_t geometry_id, const VertexBuffer& vertices, const IndexBuffer& indices) override;
        void DestroyGeometry(uint32_t geometry_id) override;

        void UpdateCommandList(const CommandList& list) override;

    private:
        std::unique_ptr<RenderBackendWebGPU> m_backend;

        std::atomic<uint32_t> m_nextTextureId = 1;
        std::atomic<uint32_t> m_nextRenderBufferId = 1;
        std::atomic<uint32_t> m_nextGeometryId = 1;

        // Копируем CommandList, чтобы выполнить его позже в методе Render()
        std::vector<Command> m_commandList;
        std::vector<ultralight::Matrix> m_matrices;
    };
}