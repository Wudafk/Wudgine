#pragma once
#include <cstdint>
#include <vector>

#include "Wudgine.Core/Core/iCoreRenderBackend.hpp"

namespace Wudgine::Core::Render::Backend {

    // Универсальные хэндлы, чтобы скрыть детали реализации
    using ResourceHandle = uint32_t;
    constexpr ResourceHandle INVALID_HANDLE = 0;

    // Описание вершинного формата
    struct VertexLayout {
        // Для простоты оставим как в iRenderer.hpp
    };

    // Описание состояния пайплайна
    struct PipelineState {
        // Тут будут шейдеры, состояние смешивания, глубина и т.д.
        // Для Ultralight нужны как минимум два состояния:
        // 1. Для сплошной заливки (Fill)
        // 2. Для заливки с текстурой и семплированием (FillPath)
    };

    // Универсальная команда на отрисовку, которую понимает бэкенд
    struct BackendDrawCall {
        ResourceHandle pipelineState;
        ResourceHandle vertexBuffer;
        ResourceHandle indexBuffer;
        ResourceHandle uniformBuffer; // Для матриц и других данных
        ResourceHandle texture1;
        ResourceHandle texture2;

        uint32_t indexCount;
        uint32_t indexOffset;

        struct Rect { int x, y, w, h; } scissorRect;
    };

    class iRenderBackend : public iCoreRenderBackend {
    public:
        virtual ~iRenderBackend() = default;

        // Управление ресурсами
        virtual ResourceHandle CreateVertexBuffer(size_t size) = 0;
        virtual void UpdateVertexBuffer(ResourceHandle handle, const void* data, size_t size) = 0;

        virtual ResourceHandle CreateIndexBuffer(size_t size) = 0;
        virtual void UpdateIndexBuffer(ResourceHandle handle, const void* data, size_t size) = 0;

        virtual ResourceHandle CreateTexture(uint32_t width, uint32_t height, const void* data) = 0;
        virtual void UpdateTexture(ResourceHandle handle, uint32_t width, uint32_t height, const void* data) = 0;

        // Универсальный uniform buffer для трансформаций и прочего
        virtual ResourceHandle CreateUniformBuffer(size_t size) = 0;
        virtual void UpdateUniformBuffer(ResourceHandle handle, const void* data, size_t size) = 0;

        virtual void DestroyResource(ResourceHandle handle) = 0;

        // Рендеринг
        virtual void BeginFrame() = 0;
        virtual void SetRenderTarget(void* targetView) = 0; // void*, т.к. тип зависит от API (WGPUTextureView, VkImageView)
        virtual void SubmitDrawCall(const BackendDrawCall& call) = 0;
        virtual void EndFrame() = 0;
    };
}
