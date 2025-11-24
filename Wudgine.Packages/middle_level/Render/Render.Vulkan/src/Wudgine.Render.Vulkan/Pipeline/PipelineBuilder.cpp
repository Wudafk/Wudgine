#include "Wudgine.Render.Vulkan/Pipeline/PipelineBuilder.hpp"
#include "Wudgine.Asset/Vertex.hpp" // ✅ Добавлено включение для Vertex
#include "Wudgine.Asset/UIVertex.hpp" // ✅ Добавлено включение для Vertex
//#include <array>
#include "Debug/Debug.hpp"

using Vertex = Wudgine::Asset::Vertex;
using UIVertex = Wudgine::Asset::UIVertex;

using namespace Wudgine::Render::Vulkan;

// ✅ Перенесены из VulkanMaterialManager.cpp
// Этот метод описывает, как данные вершин расположены в памяти
static VkVertexInputBindingDescription GetMeshBindingDescription() {
    VkVertexInputBindingDescription bindingDescription{};
    bindingDescription.binding = 0;
    bindingDescription.stride = sizeof(Wudgine::Asset::Vertex);
    bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescription;
}

static VkVertexInputBindingDescription GetUIBindingDescription() {
    VkVertexInputBindingDescription bindingDescription{};
    bindingDescription.binding = 0;
    bindingDescription.stride = sizeof(Wudgine::Asset::UIVertex);
    bindingDescription.inputRate = VK_VERTEX_INPUT_RATE_VERTEX;
    return bindingDescription;
}

static std::array<VkVertexInputAttributeDescription, 2> GetUIAttributeDescriptions() {
    std::array<VkVertexInputAttributeDescription, 2> attributeDescriptions{};

    // location 0: POSITION
    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[0].offset = offsetof(UIVertex, pos); // The offset is 0 for the first attribute

    // location 1: TEX_COORD
    attributeDescriptions[1].binding = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format = VK_FORMAT_R32G32_SFLOAT;
    attributeDescriptions[1].offset = offsetof(UIVertex, texCoord); // The offset is the size of the position vec3

    return attributeDescriptions;
}

// ✅ Перенесены из VulkanMaterialManager.cpp
// Этот метод описывает атрибуты (pos, color, normal, texCoord)
static std::array<VkVertexInputAttributeDescription, 4> GetMeshAttributeDescriptions() {
    std::array<VkVertexInputAttributeDescription, 4> attributeDescriptions{};


    // ✅ location 0: POSITION
    attributeDescriptions[0].binding = 0;
    attributeDescriptions[0].location = 0;
    attributeDescriptions[0].format = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[0].offset = offsetof(Vertex, pos);

    // ✅ location 1: NORMAL
    attributeDescriptions[1].binding = 0;
    attributeDescriptions[1].location = 1;
    attributeDescriptions[1].format = VK_FORMAT_R32G32B32_SFLOAT;
    attributeDescriptions[1].offset = offsetof(Vertex, normal);

    // ✅ location 2: TANGENT (vec4)
    attributeDescriptions[2].binding = 0;
    attributeDescriptions[2].location = 2;
    attributeDescriptions[2].format = VK_FORMAT_R32G32B32A32_SFLOAT;
    attributeDescriptions[2].offset = offsetof(Vertex, tangent);

    // ✅ location 3: TEXCOORD_0 (vec2)
    attributeDescriptions[3].binding = 0;
    attributeDescriptions[3].location = 3;
    attributeDescriptions[3].format = VK_FORMAT_R32G32_SFLOAT;
    attributeDescriptions[3].offset = offsetof(Vertex, texCoord);

    return attributeDescriptions;
}

PipelineBuilder::PipelineBuilder(
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> renderPass
)
        : m_device(device),
          m_renderPass(renderPass) {
    // Базовая инициализация структур, чтобы избежать мусора.
    memset(m_shaderStages, 0, sizeof(m_shaderStages));
    memset(&m_inputAssembly, 0, sizeof(m_inputAssembly));
    memset(&m_rasterizer, 0, sizeof(m_rasterizer));
    memset(&m_depthStencil, 0, sizeof(m_depthStencil));
    memset(&m_colorBlendAttachment, 0, sizeof(m_colorBlendAttachment));

    // Устанавливаем типы структур по умолчанию
    m_shaderStages[0].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    m_shaderStages[1].sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
    m_inputAssembly.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
    m_rasterizer.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
    m_depthStencil.sType = VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO;

    m_inputAssembly.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    m_inputAssembly.primitiveRestartEnable = VK_FALSE;

}

PipelineBuilder &PipelineBuilder::setShaders(VkShaderModule vertShader, VkShaderModule fragShader) {
    m_shaderStages[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    m_shaderStages[0].module = vertShader;
    m_shaderStages[0].pName = "main";

    m_shaderStages[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    m_shaderStages[1].module = fragShader;
    m_shaderStages[1].pName = "main";
    return *this;
}

PipelineBuilder &
PipelineBuilder::setRasterizer(VkPolygonMode polygonMode, VkCullModeFlagBits cullMode, VkFrontFace frontFace) {
    m_rasterizer.depthClampEnable = VK_FALSE;
    m_rasterizer.rasterizerDiscardEnable = VK_FALSE;
    m_rasterizer.polygonMode = polygonMode;
    m_rasterizer.lineWidth = 1.0f;
    m_rasterizer.cullMode = cullMode;
    m_rasterizer.frontFace = frontFace;
    m_rasterizer.depthBiasEnable = VK_FALSE;
    m_rasterizer.depthBiasConstantFactor = 0.0f;
    m_rasterizer.depthBiasClamp = 0.0f;
    m_rasterizer.depthBiasSlopeFactor = 0.0f;
    return *this;
}

PipelineBuilder &PipelineBuilder::setDepthState(bool depthTestEnable, bool depthWriteEnable, VkCompareOp compareOp) {
    m_depthStencil.depthTestEnable = depthTestEnable ? VK_TRUE : VK_FALSE;
    m_depthStencil.depthWriteEnable = depthWriteEnable ? VK_TRUE : VK_FALSE;
    m_depthStencil.depthCompareOp = compareOp;
    m_depthStencil.depthBoundsTestEnable = VK_FALSE;
    m_depthStencil.minDepthBounds = 0.0f;
    m_depthStencil.maxDepthBounds = 1.0f;
    m_depthStencil.stencilTestEnable = VK_FALSE;
    m_depthStencil.front = {};
    m_depthStencil.back = {};
    return *this;
}

PipelineBuilder &PipelineBuilder::setColorBlendState(bool alphaBlending, VkBlendFactor srcColorBlendFactor,
                                                     VkBlendFactor dstColorBlendFactor) {
    m_colorBlendAttachment.colorWriteMask =
            VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    m_colorBlendAttachment.blendEnable = alphaBlending ? VK_TRUE : VK_FALSE;
    m_colorBlendAttachment.srcColorBlendFactor = srcColorBlendFactor;
    m_colorBlendAttachment.dstColorBlendFactor = dstColorBlendFactor;
    m_colorBlendAttachment.colorBlendOp = VK_BLEND_OP_ADD;
    m_colorBlendAttachment.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE;
    m_colorBlendAttachment.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO;
    m_colorBlendAttachment.alphaBlendOp = VK_BLEND_OP_ADD;
    return *this;
}

PipelineBuilder &PipelineBuilder::setUI(bool isUI) {
    this->isUI = isUI;
    return *this;
}

// ✅ Обновленный метод build
VkPipeline PipelineBuilder::build(VkPipelineLayout pipelineLayout, const VkExtent2D &extent) {
    // Входные данные вершин
    VkPipelineVertexInputStateCreateInfo vertexInputInfo = {};
    vertexInputInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
    if (isUI) {
        auto bindingDescription = GetUIBindingDescription();
        auto attributeDescriptions = GetUIAttributeDescriptions();
        vertexInputInfo.vertexBindingDescriptionCount = 1;
        vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;
        vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
        vertexInputInfo.pVertexAttributeDescriptions = attributeDescriptions.data();
    } else {
        auto bindingDescription = GetMeshBindingDescription();
        auto attributeDescriptions = GetMeshAttributeDescriptions();
        vertexInputInfo.vertexBindingDescriptionCount = 1;
        vertexInputInfo.pVertexBindingDescriptions = &bindingDescription;
        vertexInputInfo.vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size());
        vertexInputInfo.pVertexAttributeDescriptions = attributeDescriptions.data();
    }

    // Вид и область просмотра
    VkViewport viewport = {};
    viewport.x = 0.0f;
    viewport.y = 0.0f;
    viewport.width = static_cast<float>(extent.width);
    viewport.height = static_cast<float>(extent.height);
    viewport.minDepth = 0.0f;
    viewport.maxDepth = 1.0f;

    VkRect2D scissor = {};
    scissor.offset = {0, 0};
    scissor.extent = extent;

    VkPipelineViewportStateCreateInfo viewportState = {};
    viewportState.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
    viewportState.viewportCount = 1;
    viewportState.pViewports = &viewport;
    viewportState.scissorCount = 1;
    viewportState.pScissors = &scissor;

    // Мультисэмплинг
    VkPipelineMultisampleStateCreateInfo multisampling = {};
    multisampling.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
    multisampling.sampleShadingEnable = VK_FALSE;
    multisampling.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
    multisampling.minSampleShading = 1.0f;
    multisampling.pSampleMask = nullptr;
    multisampling.alphaToCoverageEnable = VK_FALSE;
    multisampling.alphaToOneEnable = VK_FALSE;

    // Состояние смешивания цветов
    VkPipelineColorBlendStateCreateInfo colorBlending = {};
    colorBlending.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
    colorBlending.logicOpEnable = VK_FALSE;
    colorBlending.logicOp = VK_LOGIC_OP_COPY;
    colorBlending.attachmentCount = 1;
    colorBlending.pAttachments = &m_colorBlendAttachment;
    colorBlending.blendConstants[0] = 0.0f;
    colorBlending.blendConstants[1] = 0.0f;
    colorBlending.blendConstants[2] = 0.0f;
    colorBlending.blendConstants[3] = 0.0f;


    // 1. Указываем, какие параметры будут изменяться динамически
    std::vector<VkDynamicState> dynamicStates = {
        VK_DYNAMIC_STATE_VIEWPORT,
        VK_DYNAMIC_STATE_SCISSOR
    };

    VkPipelineDynamicStateCreateInfo dynamicState{};
    dynamicState.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
    dynamicState.dynamicStateCount = static_cast<uint32_t>(dynamicStates.size());
    dynamicState.pDynamicStates = dynamicStates.data();

    // Сборка финальной структуры
    VkGraphicsPipelineCreateInfo pipelineInfo = {};
    pipelineInfo.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
    pipelineInfo.stageCount = 2;
    pipelineInfo.pStages = m_shaderStages;
    pipelineInfo.pVertexInputState = &vertexInputInfo;
    pipelineInfo.pInputAssemblyState = &m_inputAssembly;
    pipelineInfo.pViewportState = &viewportState;
    pipelineInfo.pRasterizationState = &m_rasterizer;
    pipelineInfo.pMultisampleState = &multisampling;
    pipelineInfo.pDepthStencilState = &m_depthStencil;
    pipelineInfo.pColorBlendState = &colorBlending;
    pipelineInfo.pDynamicState = &dynamicState;
    pipelineInfo.layout = pipelineLayout; // ✅ ИСПОЛЬЗУЕМ ПЕРЕДАННЫЙ LAYOUT
    pipelineInfo.renderPass = m_renderPass->handle;
    if (isUI) {
        pipelineInfo.subpass = 1;
    } else {
        pipelineInfo.subpass = 0;
    }
    pipelineInfo.basePipelineHandle = VK_NULL_HANDLE;
    pipelineInfo.basePipelineIndex = -1;

    VkPipeline graphicsPipeline;
    if (vkCreateGraphicsPipelines(m_device->handle, VK_NULL_HANDLE, 1, &pipelineInfo, nullptr, &graphicsPipeline) !=
        VK_SUCCESS) {
        DEBUG::Throw("Failed to create graphics pipeline!");
    }

    return graphicsPipeline;
}