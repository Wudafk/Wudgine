#include "Wudgine.Core.Render.Backend.WebGPU/RenderBackendWebGPU.h"
#include <iostream>

// Простой WGSL шейдер
const char* shaderSource = R"(
    struct VertexInput {
        @location(0) position: vec2<f32>,
        @location(1) color: vec4<f32>,
        @location(2) texCoord: vec2<f32>,
    };

    struct VertexOutput {
        @builtin(position) position: vec4<f32>,
        @location(0) color: vec4<f32>,
        @location(1) texCoord: vec2<f32>,
    };

    struct Uniforms {
        transform: mat4x4<f32>,
    };
    @group(0) @binding(0) var<uniform> uniforms: Uniforms;
    @group(0) @binding(1) var mainSampler: sampler;
    @group(0) @binding(2) var mainTexture: texture_2d<f32>;

    @vertex
    fn vs_main(in: VertexInput) -> VertexOutput {
        var out: VertexOutput;
        out.position = uniforms.transform * vec4<f32>(in.position, 0.0, 1.0);
        out.color = in.color;
        out.texCoord = in.texCoord;
        return out;
    }

    @fragment
    fn fs_main(in: VertexOutput) -> @location(0) vec4<f32> {
        return in.color * textureSample(mainTexture, mainSampler, in.texCoord);
    }
)";


RenderBackendWebGPU::RenderBackendWebGPU(WGPUDevice device, WGPUQueue queue, WGPUTextureFormat swapChainFormat)
    : m_device(device), m_queue(queue), m_swapChainFormat(swapChainFormat) {

    // Создаем Uniform Buffer
    WGPUBufferDescriptor uniformDesc = {};
    uniformDesc.usage = WGPUBufferUsage_CopyDst | WGPUBufferUsage_Uniform;
    uniformDesc.size = sizeof(ultralight::Matrix4x4);
    m_uniformBuffer = wgpuDeviceCreateBuffer(m_device, &uniformDesc);

    InitPipelines();
}

RenderBackendWebGPU::~RenderBackendWebGPU() {
    for (auto const& [id, geo] : m_geometries) {
        wgpuBufferDestroy(geo.vertexBuffer);
        wgpuBufferRelease(geo.vertexBuffer);
        wgpuBufferDestroy(geo.indexBuffer);
        wgpuBufferRelease(geo.indexBuffer);
    }
    for (auto const& [id, tex] : m_textures) {
        wgpuTextureViewRelease(tex.view);
        wgpuTextureDestroy(tex.texture);
        wgpuTextureRelease(tex.texture);
        wgpuSamplerRelease(tex.sampler);
    }
    wgpuBufferDestroy(m_uniformBuffer);
    wgpuBufferRelease(m_uniformBuffer);
    wgpuRenderPipelineRelease(m_fillPipeline);
    wgpuRenderPipelineRelease(m_fillPathPipeline);
    wgpuBindGroupLayoutRelease(m_bindGroupLayout);
}

void RenderBackendWebGPU::InitPipelines() {
    // 1. Шейдерный модуль
    WGPUShaderModuleWGSLDescriptor wgslDesc = {};
    wgslDesc.chain.sType = WGPUSType_ShaderModuleWGSLDescriptor;
    wgslDesc.code = shaderSource;

    WGPUShaderModuleDescriptor shaderDesc = {};
    shaderDesc.nextInChain = &wgslDesc.chain;
    WGPUShaderModule shaderModule = wgpuDeviceCreateShaderModule(m_device, &shaderDesc);

    // 2. Bind Group Layout
    WGPUBindGroupLayoutEntry bgLayoutEntries[3] = {};
    bgLayoutEntries[0].binding = 0;
    bgLayoutEntries[0].visibility = WGPUShaderStage_Vertex;
    bgLayoutEntries[0].buffer.type = WGPUBufferBindingType_Uniform;

    bgLayoutEntries[1].binding = 1;
    bgLayoutEntries[1].visibility = WGPUShaderStage_Fragment;
    bgLayoutEntries[1].sampler.type = WGPUSamplerBindingType_Filtering;

    bgLayoutEntries[2].binding = 2;
    bgLayoutEntries[2].visibility = WGPUShaderStage_Fragment;
    bgLayoutEntries[2].texture.sampleType = WGPUTextureSampleType_Float;

    WGPUBindGroupLayoutDescriptor bgLayoutDesc = {};
    bgLayoutDesc.entryCount = 3;
    bgLayoutDesc.entries = bgLayoutEntries;
    m_bindGroupLayout = wgpuDeviceCreateBindGroupLayout(m_device, &bgLayoutDesc);

    // 3. Pipeline Layout
    WGPUPipelineLayoutDescriptor layoutDesc = {};
    layoutDesc.bindGroupLayoutCount = 1;
    layoutDesc.bindGroupLayouts = &m_bindGroupLayout;
    WGPUPipelineLayout pipelineLayout = wgpuDeviceCreatePipelineLayout(m_device, &layoutDesc);

    // 4. Vertex Buffer Layout
    WGPUVertexAttribute vertAttrs[3] = {};
    vertAttrs[0].format = WGPUVertexFormat_Float32x2; // pos
    vertAttrs[0].offset = offsetof(ultralight::Vertex_2f_4ub_2f, pos);
    vertAttrs[0].shaderLocation = 0;
    vertAttrs[1].format = WGPUVertexFormat_Unorm8x4; // color
    vertAttrs[1].offset = offsetof(ultralight::Vertex_2f_4ub_2f, color);
    vertAttrs[1].shaderLocation = 1;
    vertAttrs[2].format = WGPUVertexFormat_Float32x2; // tex
    vertAttrs[2].offset = offsetof(ultralight::Vertex_2f_4ub_2f, tex);
    vertAttrs[2].shaderLocation = 2;

    WGPUVertexBufferLayout vbLayout = {};
    vbLayout.arrayStride = sizeof(ultralight::Vertex_2f_4ub_2f);
    vbLayout.attributeCount = 3;
    vbLayout.attributes = vertAttrs;

    // 5. Render Pipeline
    WGPURenderPipelineDescriptor pipelineDesc = {};
    pipelineDesc.layout = pipelineLayout;

    pipelineDesc.vertex.module = shaderModule;
    pipelineDesc.vertex.entryPoint = "vs_main";
    pipelineDesc.vertex.bufferCount = 1;
    pipelineDesc.vertex.buffers = &vbLayout;

    WGPUFragmentState fragmentState = {};
    fragmentState.module = shaderModule;
    fragmentState.entryPoint = "fs_main";
    WGPUColorTargetState colorTarget = {};
    colorTarget.format = m_swapChainFormat;
    // Настройка блендинга для UI
    colorTarget.blend = new WGPUBlendState();
    colorTarget.blend->color.operation = WGPUBlendOperation_Add;
    colorTarget.blend->color.srcFactor = WGPUBlendFactor_One;
    colorTarget.blend->color.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;
    colorTarget.blend->alpha.operation = WGPUBlendOperation_Add;
    colorTarget.blend->alpha.srcFactor = WGPUBlendFactor_One;
    colorTarget.blend->alpha.dstFactor = WGPUBlendFactor_OneMinusSrcAlpha;

    colorTarget.writeMask = WGPUColorWriteMask_All;
    fragmentState.targetCount = 1;
    fragmentState.targets = &colorTarget;
    pipelineDesc.fragment = &fragmentState;

    pipelineDesc.primitive.topology = WGPUPrimitiveTopology_TriangleList;
    pipelineDesc.primitive.cullMode = WGPUCullMode_None;

    // TODO: Создать разные пайплайны для Fill и FillPath, отличающиеся blend state'ами
    m_fillPipeline = wgpuDeviceCreateRenderPipeline(m_device, &pipelineDesc);
    m_fillPathPipeline = wgpuDeviceCreateRenderPipeline(m_device, &pipelineDesc); // Для примера тот же самый

    wgpuShaderModuleRelease(shaderModule);
    wgpuPipelineLayoutRelease(pipelineLayout);
}

void RenderBackendWebGPU::CreateTexture(uint32_t texture_id, uint32_t width, uint32_t height, const void* data) {
    if (m_textures.count(texture_id)) DestroyTexture(texture_id);

    Texture newTex;
    newTex.width = width;
    newTex.height = height;

    WGPUTextureDescriptor texDesc = {};
    texDesc.size = { width, height, 1 };
    texDesc.format = WGPUTextureFormat_BGRA8Unorm; // Ultralight использует BGRA
    texDesc.usage = WGPUTextureUsage_TextureBinding | WGPUTextureUsage_CopyDst | WGPUTextureUsage_RenderAttachment;
    texDesc.mipLevelCount = 1;
    texDesc.sampleCount = 1;

    newTex.texture = wgpuDeviceCreateTexture(m_device, &texDesc);

    WGPUTextureViewDescriptor viewDesc = {};
    viewDesc.format = texDesc.format;
    viewDesc.dimension = WGPUTextureViewDimension_2D;
    viewDesc.mipLevelCount = 1;
    viewDesc.arrayLayerCount = 1;
    newTex.view = wgpuTextureCreateView(newTex.texture, &viewDesc);

    WGPUSamplerDescriptor samplerDesc = {};
    samplerDesc.minFilter = WGPUFilterMode_Linear;
    samplerDesc.magFilter = WGPUFilterMode_Linear;
    newTex.sampler = wgpuDeviceCreateSampler(m_device, &samplerDesc);

    if (data) {
        UpdateTexture(texture_id, data);
    }

    m_textures[texture_id] = newTex;
}

void RenderBackendWebGPU::UpdateTexture(uint32_t texture_id, const void* data) {
    auto it = m_textures.find(texture_id);
    if (it == m_textures.end()) return;

    const Texture& tex = it->second;

    WGPUImageCopyTexture dest = {};
    dest.texture = tex.texture;
    dest.mipLevel = 0;

    WGPUTextureDataLayout layout = {};
    layout.bytesPerRow = tex.width * 4;
    layout.rowsPerImage = tex.height;

    WGPUExtent3D size = { tex.width, tex.height, 1 };

    wgpuQueueWriteTexture(m_queue, &dest, data, tex.width * tex.height * 4, &layout, &size);
}


void RenderBackendWebGPU::DestroyTexture(uint32_t texture_id) {
    auto it = m_textures.find(texture_id);
    if (it != m_textures.end()) {
        wgpuTextureViewRelease(it->second.view);
        wgpuTextureDestroy(it->second.texture);
        wgpuTextureRelease(it->second.texture);
        wgpuSamplerRelease(it->second.sampler);
        m_textures.erase(it);
    }
}

void RenderBackendWebGPU::CreateOrUpdateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices, bool isUpdate) {
    if (isUpdate && !m_geometries.count(geometry_id)) {
        return; // Нечего обновлять
    }

    if (!isUpdate) {
        m_geometries[geometry_id] = Geometry{};
    }

    Geometry& geo = m_geometries[geometry_id];
    geo.indexCount = indices.size;

    // Vertex Buffer
    if (geo.vertexBuffer) wgpuBufferRelease(geo.vertexBuffer);
    WGPUBufferDescriptor vbDesc = {};
    vbDesc.size = vertices.size;
    vbDesc.usage = WGPUBufferUsage_Vertex | WGPUBufferUsage_CopyDst;
    vbDesc.mappedAtCreation = true;
    geo.vertexBuffer = wgpuDeviceCreateBuffer(m_device, &vbDesc);
    memcpy(wgpuBufferGetMappedRange(geo.vertexBuffer, 0, vertices.size), vertices.data, vertices.size);
    wgpuBufferUnmap(geo.vertexBuffer);

    // Index Buffer
    if (geo.indexBuffer) wgpuBufferRelease(geo.indexBuffer);
    WGPUBufferDescriptor ibDesc = {};
    ibDesc.size = indices.size;
    ibDesc.usage = WGPUBufferUsage_Index | WGPUBufferUsage_CopyDst;
    ibDesc.mappedAtCreation = true;
    geo.indexBuffer = wgpuDeviceCreateBuffer(m_device, &ibDesc);
    memcpy(wgpuBufferGetMappedRange(geo.indexBuffer, 0, indices.size), indices.data, indices.size);
    wgpuBufferUnmap(geo.indexBuffer);
}

void RenderBackendWebGPU::CreateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices) {
    CreateOrUpdateGeometry(geometry_id, vertices, indices, false);
}
void RenderBackendWebGPU::UpdateGeometry(uint32_t geometry_id, const ultralight::VertexBuffer& vertices, const ultralight::IndexBuffer& indices) {
    CreateOrUpdateGeometry(geometry_id, vertices, indices, true);
}

void RenderBackendWebGPU::DestroyGeometry(uint32_t geometry_id) {
    auto it = m_geometries.find(geometry_id);
    if (it != m_geometries.end()) {
        wgpuBufferDestroy(it->second.vertexBuffer);
        wgpuBufferRelease(it->second.vertexBuffer);
        wgpuBufferDestroy(it->second.indexBuffer);
        wgpuBufferRelease(it->second.indexBuffer);
        m_geometries.erase(it);
    }
}

void RenderBackendWebGPU::ExecuteCommandList(const ultralight::CommandList& list, WGPUTextureView renderTargetView) {
    WGPUCommandEncoderDescriptor encoderDesc = {};
    WGPUCommandEncoder encoder = wgpuDeviceCreateCommandEncoder(m_device, &encoderDesc);

    WGPURenderPassColorAttachment colorAttachment = {};
    colorAttachment.view = renderTargetView;
    colorAttachment.loadOp = WGPULoadOp_Clear;
    colorAttachment.storeOp = WGPUStoreOp_Store;
    colorAttachment.clearValue = { 0.0, 0.0, 0.0, 1.0 }; // Черный фон

    WGPURenderPassDescriptor passDesc = {};
    passDesc.colorAttachmentCount = 1;
    passDesc.colorAttachments = &colorAttachment;

    WGPURenderPassEncoder pass = wgpuCommandEncoderBeginRenderPass(encoder, &passDesc);

    for (uint32_t i = 0; i < list.size; ++i) {
        const auto& cmd = list.commands[i];
        if (cmd.command_type == ultralight::kCommandType_DrawGeometry) {
            auto geo_it = m_geometries.find(cmd.geometry_id);
            if (geo_it == m_geometries.end()) continue;

            // 1. Устанавливаем пайплайн
            if (cmd.gpu_state.shader_type == ultralight::kShaderType_Fill) {
                wgpuRenderPassEncoderSetPipeline(pass, m_fillPipeline);
            } else {
                wgpuRenderPassEncoderSetPipeline(pass, m_fillPathPipeline);
            }

            // 2. Обновляем и биндим Uniforms и Textures
            wgpuQueueWriteBuffer(m_queue, m_uniformBuffer, 0, &cmd.gpu_state.transform.data, sizeof(cmd.gpu_state.transform.data));

            auto tex_it_1 = m_textures.find(cmd.gpu_state.texture_1_id);
            // Ultralight всегда использует как минимум одну текстуру
            if (tex_it_1 == m_textures.end()) continue;

            WGPUBindGroupEntry bgEntries[3] = {};
            bgEntries[0].binding = 0;
            bgEntries[0].buffer = m_uniformBuffer;
            bgEntries[0].size = sizeof(ultralight::Matrix4x4);

            bgEntries[1].binding = 1;
            bgEntries[1].sampler = tex_it_1->second.sampler;

            bgEntries[2].binding = 2;
            bgEntries[2].textureView = tex_it_1->second.view;

            WGPUBindGroupDescriptor bgDesc = {};
            bgDesc.layout = m_bindGroupLayout;
            bgDesc.entryCount = 3;
            bgDesc.entries = bgEntries;

            WGPUBindGroup bindGroup = wgpuDeviceCreateBindGroup(m_device, &bgDesc);
            wgpuRenderPassEncoderSetBindGroup(pass, 0, bindGroup, 0, nullptr);
            wgpuBindGroupRelease(bindGroup);

            // 3. Устанавливаем буферы
            wgpuRenderPassEncoderSetVertexBuffer(pass, 0, geo_it->second.vertexBuffer, 0, WGPU_WHOLE_SIZE);
            wgpuRenderPassEncoderSetIndexBuffer(pass, geo_it->second.indexBuffer, WGPUIndexFormat_Uint32, 0, WGPU_WHOLE_SIZE);

            // 4. Viewport & Scissor
            wgpuRenderPassEncoderSetViewport(pass,
                cmd.gpu_state.viewport.left,
                cmd.gpu_state.viewport.top,
                cmd.gpu_state.viewport.right - cmd.gpu_state.viewport.left,
                cmd.gpu_state.viewport.bottom - cmd.gpu_state.viewport.top,
                0.0f, 1.0f);

            wgpuRenderPassEncoderSetScissorRect(pass,
                cmd.scissor_rect.left,
                cmd.scissor_rect.top,
                cmd.scissor_rect.right - cmd.scissor_rect.left,
                cmd.scissor_rect.bottom - cmd.scissor_rect.top);

            // 5. Рисуем
            wgpuRenderPassEncoderDrawIndexed(pass, geo_it->second.indexCount, 1, cmd.indices_offset, 0, 0);
        }
    }

    wgpuRenderPassEncoderEnd(pass);
    wgpuRenderPassEncoderRelease(pass);

    WGPUCommandBufferDescriptor cmdBufDesc = {};
    WGPUCommandBuffer cmdBuf = wgpuCommandEncoderFinish(encoder, &cmdBufDesc);
    wgpuCommandEncoderRelease(encoder);

    wgpuQueueSubmit(m_queue, 1, &cmdBuf);
    wgpuCommandBufferRelease(cmdBuf);
}