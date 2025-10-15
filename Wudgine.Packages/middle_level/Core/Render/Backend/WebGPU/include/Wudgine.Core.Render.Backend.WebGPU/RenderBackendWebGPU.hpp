#pragma once

#include <webgpu/webgpu.h>
#include <vector>
#include <unordered_map>
#include <memory>
#include "Ultralight/platform/CommandList.h"
#include "Wudgine.Core/Core/iCoreRenderBackend.hpp"

// Простая структура для хранения геометрии
struct Geometry {
    WGPUBuffer vertexBuffer = nullptr;
    WGPUBuffer indexBuffer = nullptr;
    uint32_t indexCount = 0;
};

// Простая структура для хранения текстуры
struct Texture {
    WGPUTexture texture = nullptr;
    WGPUTextureView view = nullptr;
    WGPUSampler sampler = nullptr;
    uint32_t width = 0;
    uint32_t height = 0;
};

class RenderBackendWebGPU : public Wudgine::Core::iCoreRenderBackend {
public:
    RenderBackendWebGPU(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat swapChainFormat);
    ~RenderBackendWebGPU();

    void CreateTexture(uint32_t texture_id, uint32_t width, uint32_t height, const void* data);
    void UpdateTexture(uint32_t texture_id, const void* data);
    void DestroyTexture(uint32_t texture_id);

    void CreateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices);
    void UpdateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices);
    void DestroyGeometry(uint32_t geometry_id);

    // Главный метод рендеринга
    void ExecuteCommandList(const ultralight::CommandList& list, WGPUTextureView renderTargetView);

private:
    void InitPipelines();
    void CreateOrUpdateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices, bool isUpdate);

    WGPUDevice m_device;
    WGPUQueue m_queue;
    WGPUTextureFormat m_swapChainFormat;

    // Хранилища для ресурсов
    std::unordered_map<uint32_t, Geometry> m_geometries;
    std::unordered_map<uint32_t, Texture> m_textures;

    // Uniform Buffer для трансформаций
    WGPUBuffer m_uniformBuffer;
    WGPUBindGroupLayout m_bindGroupLayout;

    // Пайплайны для разных состояний Ultralight
    WGPURenderPipeline m_fillPipeline;
    WGPURenderPipeline m_fillPathPipeline;
};