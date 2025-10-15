#pragma once
#include <Ultralight/Ultralight.h>
#include <webgpu/webgpu.hpp> // Нативный C++ заголовок WebGPU

#include <memory>
#include <vector>
#include <map>

// Структура для хранения геометрии
struct Geometry {
    wgpu::Buffer vertexBuffer;
    wgpu::Buffer indexBuffer;
    uint32_t indexCount;
};

// Структура для хранения текстуры и сэмплера
struct Texture {
    wgpu::Texture texture;
    wgpu::TextureView view;
    wgpu::Sampler sampler;
};

// Фабрика для создания нашего драйвера
class WebGPUDriverFactory : public ultralight::GPUDriverFactory {
public:
    WebGPUDriverFactory(wgpu::Device device, wgpu::Queue queue);
    virtual ~WebGPUDriverFactory() = default;
    virtual ultralight::GPUDriver* CreateGPUDriver() override;
private:
    wgpu::Device device_;
    wgpu::Queue queue_;
};


class WebGPUDriver : public ultralight::GPUDriver {
public:
    // Конструктор принимает готовые объекты Device и Queue от вашего приложения
    WebGPUDriver(wgpu::Device device, wgpu::Queue queue);
    virtual ~WebGPUDriver();

    // Главный метод, вызываемый в вашем цикле рендеринга.
    // Возвращает CommandBuffer для отправки в очередь.
    wgpu::CommandBuffer Render(wgpu::TextureView targetView);

    // *** Реализация интерфейса ultralight::GPUDriver ***
    virtual void BeginSynchronize() override;
    virtual void EndSynchronize() override;

    virtual uint32_t NextTextureId() override;
    virtual void CreateTexture(uint32_t texture_id, ultralight::Ref<ultralight::Bitmap> bitmap) override;
    virtual void UpdateTexture(uint32_t texture_id, ultralight::Ref<ultralight::Bitmap> bitmap) override;
    virtual void BindTexture(uint8_t texture_unit, uint32_t texture_id) override;
    virtual void DestroyTexture(uint32_t texture_id) override;

    virtual uint32_t NextRenderBufferId() override;
    virtual void CreateRenderBuffer(uint32_t render_buffer_id, const ultralight::RenderBuffer& buffer) override;
    virtual void BindRenderBuffer(uint32_t render_buffer_id) override;
    virtual void ClearRenderBuffer(uint32_t render_buffer_id) override;
    virtual void DestroyRenderBuffer(uint32_t render_buffer_id) override;

    virtual uint32_t NextGeometryId() override;
    virtual void CreateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices) override;
    virtual void UpdateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices) override;
    virtual void DrawGeometry(uint32_t geometry_id, uint32_t indices_count, uint32_t indices_offset, const ultralight::GPUState& state) override;
    virtual void DestroyGeometry(uint32_t geometry_id) override;

    virtual void UpdateCommandList(const ultralight::CommandList& list) override;
    virtual bool HasCommandsPending() override;
    virtual void DrawCommandList() override;

private:
    void InitPipelines();
    std::string LoadShaderSource(const std::string& path);
    wgpu::RenderPipeline CreatePipeline(wgpu::ShaderModule shaderModule, const std::string& vs_entry, const std::string& fs_entry);

    wgpu::Device device_;
    wgpu::Queue queue_;

    uint32_t next_texture_id_ = 1;
    uint32_t next_geometry_id_ = 1;

    std::map<uint32_t, Texture> textures_;
    std::map<uint32_t, Geometry> geometries_;

    wgpu::RenderPipeline fill_pipeline_;
    wgpu::RenderPipeline fill_path_pipeline_;

    // Кэшированный список команд от Ultralight
    ultralight::CommandList command_list_cache_;
    std::vector<ultralight::Command> commands_;
    bool has_new_commands_ = false;
};