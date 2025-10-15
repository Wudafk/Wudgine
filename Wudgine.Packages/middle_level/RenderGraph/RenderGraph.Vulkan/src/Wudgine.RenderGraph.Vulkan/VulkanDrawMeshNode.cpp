#include "Wudgine.RenderGraph.Vulkan/VulkanDrawMeshNode.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include "Wudgine.Render.Vulkan/Mesh/VulkanMeshManager.hpp"
#include "Wudgine.Render.Vulkan/Material/VulkanMaterialManager.hpp"
#include "Wudgine.Render.Vulkan/Buffer/VulkanBufferManager.hpp"
#include "Wudgine.Render.Vulkan/DescriptorPool/VulkanDescriptorPoolManager.hpp"
#include <stdexcept>
#include <iostream>

using namespace Wudgine::Render::Vulkan;
using namespace Wudgine::RenderGraph::Vulkan;

VulkanDrawMeshNode::VulkanDrawMeshNode(MeshId meshId, MaterialId materialId, const Math::mat4& transform)
        : m_meshId(meshId),
          m_materialId(materialId),
          m_transform(transform) {

    m_inputResources = {
            {"cube_vertices", RenderGraphResourceType::Buffer, ResourceAccess::ReadOnly, TextureLayout::Undefined},
            {"cube_indices", RenderGraphResourceType::Buffer, ResourceAccess::ReadOnly, TextureLayout::Undefined},
            {"cube_ubo", RenderGraphResourceType::Buffer, ResourceAccess::ReadOnly, TextureLayout::Undefined},
    };

    m_outputResources = {
            {"swapchain_image", RenderGraphResourceType::Texture, ResourceAccess::WriteOnly, TextureLayout::ColorAttachment}
    };
}




// VulkanDrawMeshNode.cpp

//uint32_t VulkanDrawMeshNode::GetTextureCount(VulkanRenderer* renderer) {
//    auto materialManager = renderer->GetMaterialManager();
//    auto vulkanMaterialManager = static_cast<VulkanMaterialManager*>(renderer->GetMaterialManager());
//    const auto& materialResources = vulkanMaterialManager->GetMaterialResources(m_materialId);
//    return static_cast<uint32_t>(materialResources.materialAsset->textures.size());
//}
//
//bool VulkanDrawMeshNode::HasUbo(VulkanRenderer* renderer) const {
//    auto materialManager = renderer->GetMaterialManager();
//    auto vulkanMaterialManager = static_cast<VulkanMaterialManager*>(renderer->GetMaterialManager());
//    const auto& materialResources = vulkanMaterialManager->GetMaterialResources(m_materialId);
//    return materialResources.hasUbo;
//}

void VulkanDrawMeshNode::Execute(const RenderGraphContext& context) {
    auto renderer = static_cast<VulkanRenderer*>(context.renderer);//TODO:!
//    auto vulkanMaterialManager = static_cast<VulkanMaterialManager*>(renderer->GetMaterialManager());
//    auto vulkanMeshManager = static_cast<VulkanMeshManager*>(renderer->GetMeshManager());
//    auto vulkanBufferManager = static_cast<VulkanBufferManager*>(renderer->GetBufferManager());
    auto vulkanMaterialManager = renderer->getDIContainer()->get<VulkanMaterialManager>();
    auto vulkanMeshManager = renderer->getDIContainer()->get<VulkanMeshManager>();
    auto vulkanBufferManager = renderer->getDIContainer()->get<VulkanBufferManager>();
    auto vulkanDescriptorPoolManager = renderer->getDIContainer()->get<VulkanDescriptorPoolManager>();

    const auto& materialResources = vulkanMaterialManager->GetMaterialResources(m_materialId);
    VkCommandBuffer* vkCommandBuffer = reinterpret_cast<VkCommandBuffer*>(context.commandBuffer);

    // 1. Подготавливаем данные для UBO
    uint32_t dynamicOffset = vulkanBufferManager->GetAlignedUboSize() * context.objectIndex;
    UniformBufferObject ubo{};
    ubo.model = m_transform;
    ubo.view = context.viewMatrix;
    ubo.proj = context.perspectiveProjectionMatrix;
    void* mappedMemory = vulkanBufferManager->GetMappedMemory(context.objectIndex);
    memcpy(mappedMemory, &ubo, sizeof(ubo));

    // ✅ ИСПРАВЛЕНО: VulkanDrawMeshNode больше не знает о текстурах
    VkDescriptorSet descriptorSet = vulkanMaterialManager->AllocateAndUpdateDescriptorSet(
            m_materialId,
            context.currentFrame,
            vulkanBufferManager->GetUboBuffer(context.currentFrame) // Передаем структуру UBO
    );

    // Привязываем пайплайн
    vkCmdBindPipeline(*vkCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, materialResources.pipeline);

    // Привязываем дескриптор-сеты
    uint32_t dynamicOffsetCount = 1;
    const uint32_t* pDynamicOffsets = &dynamicOffset;

    vkCmdBindDescriptorSets(
            *vkCommandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            materialResources.pipelineLayout,
            0,
            1,
            &descriptorSet,
            dynamicOffsetCount,
            pDynamicOffsets
    );

    // Привязываем буферы и отрисовываем
    const auto& meshBuffers = vulkanMeshManager->GetMeshBuffers(m_meshId);
    VkBuffer vertexBuffers[] = {meshBuffers.vertexBuffer};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(*vkCommandBuffer, 0, 1, vertexBuffers, offsets);
    vkCmdBindIndexBuffer(*vkCommandBuffer, meshBuffers.indexBuffer, 0, VK_INDEX_TYPE_UINT16);
    vkCmdDrawIndexed(*vkCommandBuffer, meshBuffers.indexCount, 1, 0, 0, 0);
}
//void VulkanDrawMeshNode::Execute(const RenderGraphContext& context) {
//    // 1. Получаем менеджеры
//    auto renderer = static_cast<VulkanRenderer*>(context.renderer);
//    auto vulkanMaterialManager = static_cast<VulkanMaterialManager*>(renderer->GetMaterialManager());
//    auto bufferManager = renderer->GetBufferManager();
//    auto meshManager = static_cast<VulkanMeshManager*>(renderer->GetMeshManager());
//
//    // 2. Получаем ресурсы (буферы и т.д.)
//    const auto& meshBuffers = meshManager->GetMeshBuffers(m_meshId);
//    const auto& materialResources = vulkanMaterialManager->GetMaterialResources(m_materialId);
//    VkCommandBuffer vkCommandBuffer = static_cast<VkCommandBuffer>(context.commandBuffer);
//
//    vulkanMaterialManager->UpdateDescriptorSet(m_materialId, context.currentFrame);
//
//    // 3. Обновляем UBO для текущего объекта.
//    UniformBufferObject ubo{};
//    ubo.model = m_transform;
//    ubo.view = context.viewMatrix;
//    ubo.proj = context.projectionMatrix;
//    bufferManager->UpdateUbo(ubo, context.objectIndex);
//
//    // 4. Расчитываем динамический оффсет
//    uint32_t dynamicOffset = context.objectIndex * bufferManager->GetAlignedUboSize();
//
//    // 5. Привязываем пайплайн
//    vkCmdBindPipeline(vkCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, materialResources.pipeline);
//
//    // 6. Получаем дескриптор-сет для ТЕКУЩЕГО КАДРА
//    const VkDescriptorSet& descriptorSet = vulkanMaterialManager->GetDescriptorSet(
//            m_materialId,
//            renderer->GetCurrentFrame()
//    );
//
//    // 7. Привязываем дескриптор-сеты.
//    // Привязываем ТОЛЬКО ОДИН РАЗ за кадр (или за смену материала)
//    uint32_t dynamicOffsetCount = materialResources.hasUbo ? 1 : 0;
//    const uint32_t* pDynamicOffsets = materialResources.hasUbo ? &dynamicOffset : nullptr;
//
//    vkCmdBindDescriptorSets(
//            vkCommandBuffer,
//            VK_PIPELINE_BIND_POINT_GRAPHICS,
//            materialResources.pipelineLayout,
//            0,
//            1,
//            &descriptorSet,
//            dynamicOffsetCount,
//            pDynamicOffsets
//    );
//
//    // 8. Привязываем вершинный и индексный буферы
//    VkBuffer vertexBuffers[] = {meshBuffers.vertexBuffer};
//    VkDeviceSize offsets[] = {0};
//    vkCmdBindVertexBuffers(vkCommandBuffer, 0, 1, vertexBuffers, offsets);
//    vkCmdBindIndexBuffer(vkCommandBuffer, meshBuffers.indexBuffer, 0, VK_INDEX_TYPE_UINT16);
//
//    // 9. Отрисовываем
//    vkCmdDrawIndexed(vkCommandBuffer, meshBuffers.indexCount, 1, 0, 0, 0);
//}

const std::vector<RenderGraphResource>& VulkanDrawMeshNode::GetInputResources() const {
    return m_inputResources;
}

const std::vector<RenderGraphResource>& VulkanDrawMeshNode::GetOutputResources() const {
    return m_outputResources;
}