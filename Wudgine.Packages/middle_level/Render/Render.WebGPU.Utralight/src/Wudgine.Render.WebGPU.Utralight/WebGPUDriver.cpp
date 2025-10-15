#include "WebGPUDriver.h"
#include <fstream>
#include <sstream>
#include <vector>

// Структура униформ, должна точно соответствовать определению в WGSL
struct Uniforms {
    float transform[16]; // ultralight::Matrix4x4
    float scalar4[4];
    float vector[4];
    float clip_size[2];
    float sdf[4];
};

// ** Реализация Фабрики **
WebGPUDriverFactory::WebGPUDriverFactory(wgpu::Device device, wgpu::Queue queue)
    : device_(device), queue_(queue) {}

ultralight::GPUDriver* WebGPUDriverFactory::CreateGPUDriver() {
    return new WebGPUDriver(device_, queue_);
}


// ** Реализация Драйвера **
WebGPUDriver::WebGPUDriver(wgpu::Device device, wgpu::Queue queue)
    : device_(device), queue_(queue) {
    InitPipelines();
}

WebGPUDriver::~WebGPUDriver() {}

void WebGPUDriver::InitPipelines() {
    std::string shader_source = LoadShaderSource("shaders.wgsl");
    if (shader_source.empty()) {
        // Обработка ошибки: не удалось загрузить шейдеры
        return;
    }

    wgpu::ShaderModuleWGSLDescriptor wgslDesc;
    wgslDesc.source = shader_source.c_str();

    wgpu::ShaderModuleDescriptor shaderModuleDesc;
    shaderModuleDesc.nextInChain = &wgslDesc;
    wgpu::ShaderModule shaderModule = device_.CreateShaderModule(&shaderModuleDesc);

    fill_pipeline_ = CreatePipeline(shaderModule, "vs_main", "fs_fill_main");
    fill_path_pipeline_ = CreatePipeline(shaderModule, "vs_main", "fs_fill_path_main");
}

wgpu::RenderPipeline WebGPUDriver::CreatePipeline(wgpu::ShaderModule shaderModule, const std::string& vs_entry, const std::string& fs_entry) {
    wgpu::VertexBufferLayout vertexBufferLayout;
    std::vector<wgpu::VertexAttribute> attributes(4);
    attributes[0] = { wgpu::VertexFormat::Float32x2, 0, 0 };  // a_Position
    attributes[1] = { wgpu::VertexFormat::Unorm8x4, 8, 1 };  // a_Color
    attributes[2] = { wgpu::VertexFormat::Float32x2, 12, 2 }; // a_TexCoord
    attributes[3] = { wgpu::VertexFormat::Float32x2, 20, 3 }; // a_ObjCoord
    vertexBufferLayout.attributeCount = attributes.size();
    vertexBufferLayout.attributes = attributes.data();
    vertexBufferLayout.arrayStride = sizeof(ultralight::Vertex_2f_4ub_2f_2f);

    wgpu::BlendState blendState;
    blendState.color = { wgpu::BlendOperation::Add, wgpu::BlendFactor::One, wgpu::BlendFactor::OneMinusSrcAlpha };
    blendState.alpha = { wgpu::BlendOperation::Add, wgpu::BlendFactor::One, wgpu::BlendFactor::OneMinusSrcAlpha };

    wgpu::ColorTargetState colorTarget;
    colorTarget.format = wgpu::TextureFormat::BGRA8Unorm; // Основной формат SwapChain
    colorTarget.blend = &blendState;
    colorTarget.writeMask = wgpu::ColorWriteMask::All;

    wgpu::FragmentState fragmentState;
    fragmentState.module = shaderModule;
    fragmentState.entryPoint = fs_entry.c_str();
    fragmentState.targetCount = 1;
    fragmentState.targets = &colorTarget;

    wgpu::RenderPipelineDescriptor pipelineDesc;
    pipelineDesc.vertex = { shaderModule, vs_entry.c_str(), 1, &vertexBufferLayout };
    pipelineDesc.fragment = &fragmentState;
    pipelineDesc.primitive = { wgpu::PrimitiveTopology::TriangleList, wgpu::IndexFormat::Undefined, wgpu::FrontFace::CCW, wgpu::CullMode::None };

    return device_.CreateRenderPipeline(&pipelineDesc);
}

wgpu::CommandBuffer WebGPUDriver::Render(wgpu::TextureView targetView) {
    if (!has_new_commands_) {
        return nullptr; // Нет команд для отрисовки
    }

    wgpu::CommandEncoder encoder = device_.CreateCommandEncoder();

    wgpu::RenderPassColorAttachment colorAttachment;
    colorAttachment.view = targetView;
    colorAttachment.loadOp = wgpu::LoadOp::Load; // Загружаем, т.к. может быть 3D сцена под UI
    colorAttachment.storeOp = wgpu::StoreOp::Store;

    wgpu::RenderPassDescriptor renderPassDesc;
    renderPassDesc.colorAttachmentCount = 1;
    renderPassDesc.colorAttachments = &colorAttachment;

    wgpu::RenderPassEncoder pass = encoder.BeginRenderPass(&renderPassDesc);

    uint32_t bound_texture_id = 0;

    for (const auto& cmd : commands_) {
        switch (cmd.command_type) {
            case ultralight::kCommandType_DrawGeometry: {
                wgpu::RenderPipeline pipeline = cmd.gpu_state.shader_type == ultralight::kShaderType_Fill ? fill_pipeline_ : fill_path_pipeline_;
                pass.SetPipeline(pipeline);

                // Создание и запись Uniform Buffer
                Uniforms uniforms;
                memcpy(uniforms.transform, &cmd.gpu_state.transform.data[0], sizeof(float) * 16);
                memcpy(uniforms.scalar4, cmd.gpu_state.uniform_scalar, sizeof(float) * 4);
                memcpy(uniforms.vector, cmd.gpu_state.uniform_vector, sizeof(float) * 4 * 4);
                memcpy(uniforms.clip_size, &cmd.gpu_state.clip_size, sizeof(float) * 2);
                memcpy(uniforms.sdf, &cmd.gpu_state.sdf_params, sizeof(float) * 4);

                wgpu::Buffer uniformBuffer = device_.CreateBuffer(
                    &(wgpu::BufferDescriptor{
                        nullptr, "Uniform Buffer", wgpu::BufferUsage::Uniform | wgpu::BufferUsage::CopyDst, sizeof(Uniforms)
                    })
                );
                queue_.WriteBuffer(uniformBuffer, 0, &uniforms, sizeof(Uniforms));

                auto tex_it = textures_.find(bound_texture_id);
                if (tex_it == textures_.end()) continue;

                wgpu::BindGroupEntry bgEntries[3] = {};
                bgEntries[0].binding = 0;
                bgEntries[0].buffer = uniformBuffer;
                bgEntries[1].binding = 1;
                bgEntries[1].sampler = tex_it->second.sampler;
                bgEntries[2].binding = 2;
                bgEntries[2].view = tex_it->second.view;

                wgpu::BindGroup bindGroup = device_.CreateBindGroup(
                    &(wgpu::BindGroupDescriptor{
                        nullptr, "Bind Group", pipeline.GetBindGroupLayout(0), 3, bgEntries
                    })
                );
                pass.SetBindGroup(0, bindGroup);

                auto geo_it = geometries_.find(cmd.geometry_id);
                if (geo_it == geometries_.end()) continue;

                pass.SetVertexBuffer(0, geo_it->second.vertexBuffer);
                pass.SetIndexBuffer(geo_it->second.indexBuffer, wgpu::IndexFormat::Uint32);

                if (cmd.gpu_state.enable_scissor) {
                    pass.SetScissorRect(
                        cmd.gpu_state.scissor_rect.left, cmd.gpu_state.scissor_rect.top,
                        cmd.gpu_state.scissor_rect.width(), cmd.gpu_state.scissor_rect.height()
                    );
                }

                pass.DrawIndexed(cmd.indices_count, 1, cmd.indices_offset, 0, 0);
                break;
            }
            case ultralight::kCommandType_BindTexture: {
                bound_texture_id = cmd.texture_id;
                break;
            }
        }
    }

    pass.End();
    has_new_commands_ = false;
    return encoder.Finish();
}

void WebGPUDriver::UpdateCommandList(const ultralight::CommandList& list) {
    // Глубокое копирование команд, так как 'list' действителен только во время вызова
    commands_.assign(list.commands, list.commands + list.size);
    has_new_commands_ = !commands_.empty();
}

void WebGPUDriver::BeginSynchronize() {}
void WebGPUDriver::EndSynchronize() {}

uint32_t WebGPUDriver::NextTextureId() { return next_texture_id_++; }
void WebGPUDriver::CreateTexture(uint32_t texture_id, ultralight::Ref<ultralight::Bitmap> bitmap) {
    Texture tex;
    wgpu::TextureDescriptor texDesc;
    texDesc.size = { bitmap->width(), bitmap->height(), 1 };
    texDesc.format = wgpu::TextureFormat::BGRA8Unorm;
    texDesc.usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst;
    tex.texture = device_.CreateTexture(&texDesc);

    wgpu::ImageCopyTexture dest = { tex.texture };
    wgpu::TextureDataLayout srcLayout = { 0, bitmap->row_bytes(), bitmap->height() };
    queue_.WriteTexture(&dest, bitmap->LockPixels(), bitmap->size(), &srcLayout, &texDesc.size);
    bitmap->UnlockPixels();

    tex.view = tex.texture.CreateView();
    tex.sampler = device_.CreateSampler();
    textures_[texture_id] = tex;
}

void WebGPUDriver::UpdateTexture(uint32_t texture_id, ultralight::Ref<ultralight::Bitmap> bitmap) {
    auto it = textures_.find(texture_id);
    if (it != textures_.end()) {
        wgpu::ImageCopyTexture dest = { it->second.texture };
        wgpu::TextureDataLayout srcLayout = { 0, bitmap->row_bytes(), bitmap->height() };
        wgpu::Extent3D size = { bitmap->width(), bitmap->height(), 1 };
        queue_.WriteTexture(&dest, bitmap->LockPixels(), bitmap->size(), &srcLayout, &size);
        bitmap->UnlockPixels();
    }
}

void WebGPUDriver::DestroyTexture(uint32_t texture_id) { textures_.erase(texture_id); }

uint32_t WebGPUDriver::NextGeometryId() { return next_geometry_id_++; }
void WebGPUDriver::CreateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices) {
    Geometry geo;
    geo.vertexBuffer = device_.CreateBuffer(
        &(wgpu::BufferDescriptor{ nullptr, "Vertex Buffer", wgpu::BufferUsage::Vertex | wgpu::BufferUsage::CopyDst, vertices.size, true })
    );
    queue_.WriteBuffer(geo.vertexBuffer, 0, vertices.data, vertices.size);

    geo.indexBuffer = device_.CreateBuffer(
        &(wgpu::BufferDescriptor{ nullptr, "Index Buffer", wgpu::BufferUsage::Index | wgpu::BufferUsage::CopyDst, indices.size, true })
    );
    queue_.WriteBuffer(geo.indexBuffer, 0, indices.data, indices.size);

    geo.indexCount = indices.size / sizeof(uint32_t);
    geometries_[geometry_id] = geo;
}

void WebGPUDriver::UpdateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices) {
    auto it = geometries_.find(geometry_id);
    if (it != geometries_.end()) {
        queue_.WriteBuffer(it->second.vertexBuffer, 0, vertices.data, vertices.size);
        queue_.WriteBuffer(it->second.indexBuffer, 0, indices.data, indices.size);
    }
}

void WebGPUDriver::DestroyGeometry(uint32_t geometry_id) { geometries_.erase(geometry_id); }

// Следующие методы являются частью старого API или обрабатываются через UpdateCommandList
void WebGPUDriver::BindTexture(uint8_t, uint32_t) {}
void WebGPUDriver::DrawGeometry(uint32_t, uint32_t, uint32_t, const ultralight::GPUState&) {}
bool WebGPUDriver::HasCommandsPending() { return has_new_commands_; }
void WebGPUDriver::DrawCommandList() {}
uint32_t WebGPUDriver::NextRenderBufferId() { return 1; }
void WebGPUDriver::CreateRenderBuffer(uint32_t, const ultralight::RenderBuffer&) {}
void WebGPUDriver::BindRenderBuffer(uint32_t) {}
void WebGPUDriver::ClearRenderBuffer(uint32_t) {}
void WebGPUDriver::DestroyRenderBuffer(uint32_t) {}

std::string WebGPUDriver::LoadShaderSource(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) return "";
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}