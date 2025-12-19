#include "Wudgine.RenderGraph.Vulkan/VulkanDrawUINode.hpp"
#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"
#include "Wudgine.Render.Vulkan/Material/VulkanMaterialManager.hpp"
#include "Wudgine.Render.Vulkan/Buffer/VulkanBufferManager.hpp"
#include "Wudgine.Render.Vulkan/Mesh/VulkanMeshManager.hpp"
#include "Wudgine.Render.Vulkan/Texture/VulkanTextureManager.hpp"
#include "Wudgine.Asset.Material/Types/MaterialAsset.hpp"

#include <stdexcept>
#include <iostream>

using namespace Wudgine::Render::Vulkan;
using namespace Wudgine::RenderGraph::Vulkan;

VulkanDrawUINode::VulkanDrawUINode(Asset::AssetGUID textureGuid, const Math::mat4& transform)
        : m_textureGuid(textureGuid),
          m_transform(transform) {

    // Входные ресурсы: текстура UI и UBO
    m_inputResources = {
            {"ui_texture", RenderGraphResourceType::Texture, ResourceAccess::ReadOnly, TextureLayout::ShaderReadOnly},
            {"ui_ubo", RenderGraphResourceType::Buffer, ResourceAccess::ReadOnly, TextureLayout::Undefined}
    };

    // Выходной ресурс: финальный буфер цвета
    m_outputResources = {
            {"swapchain_image", RenderGraphResourceType::Texture, ResourceAccess::ReadWrite, TextureLayout::ColorAttachment}
    };
}

void VulkanDrawUINode::Execute(const RenderGraphContext& context) {
    auto* vkCommandBuffer = static_cast<VkCommandBuffer*>(context.commandBuffer);

    auto renderer = static_cast<VulkanRenderer*>(context.renderer);
    auto materialManager = renderer->getDIContainer()->get<VulkanMaterialManager>();
    auto meshManager = renderer->getDIContainer()->get<VulkanMeshManager>();
    auto bufferManager = renderer->getDIContainer()->get<VulkanBufferManager>();

    // 1. Обновляем UBO-данные для UI.
    // Это должно быть сделано перед отрисовкой!
    UniformBufferObject ubo{};
    ubo.proj = context.orthographicProjectionMatrix; // Используем ортогональную проекцию из контекста
    ubo.view = glm::mat4(1.0f); // Для UI матрица вида всегда единичная
    ubo.model = m_transform; // Используем матрицу трансформации из конструктора

    // Получаем доступ к mapped-пsамяти нашего отдельного UI-буфера
    void* mappedMemory = bufferManager->GetUIMappedMemory(context.currentFrame);
    if (mappedMemory) {
        memcpy(mappedMemory, &ubo, sizeof(ubo));
    }

    auto uiMaterialId = _w(materialManager->GetOrCreateUIMaterial());
    auto uiMeshId = meshManager->GetOrCreateUIMesh();

    // 2. Получаем ресурсы материала
    auto materialResources = materialManager->GetMaterialResources(uiMaterialId);

    // 3. Получаем наш новый UI-буфер из менеджера буферов
    VkBuffer uiUboBuffer = bufferManager->GetUIUboBuffer(context.currentFrame);

    // 4. Обновляем дескриптор-сет, передавая правильный UBO.
    // ВАЖНО: вам нужно изменить сигнатуру VulkanMaterialManager::AllocateAndUpdateDescriptorSet
    // чтобы он принимал VkBuffer, а не UniformBufferObject.

    auto isUI = true;
    VkDescriptorSet descriptorSet;
    if (m_useDynamicTexture) {
        // Если установлена динамическая текстура (WebView), передаем её ID
        descriptorSet = materialManager->AllocateAndUpdateDescriptorSet(
            uiMaterialId,
            context.currentFrame,
            uiUboBuffer,
            isUI,
            m_dynamicTextureId // <--- Передаем ID текстуры WebView
        );
    } else {
        // Иначе используем стандартную логику (по GUID или дефолтную)
        descriptorSet = materialManager->AllocateAndUpdateDescriptorSet(
            uiMaterialId,
            context.currentFrame,
            uiUboBuffer,
            isUI
        );
    }

    // 5. Привязываем пайплайн UI
    vkCmdBindPipeline(*vkCommandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, materialResources.pipeline);

    uint32_t dynamicOffset = 0;

    // 6. Привязываем дескриптор-сет.
    // Так как у нас отдельный буфер для UI, нам не нужен динамический оффсет.
    vkCmdBindDescriptorSets(
            *vkCommandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            materialResources.pipelineLayout,
            0,
            1,
            &descriptorSet,
            0, // dynamicOffsetCount
            nullptr // pDynamicOffsets
    );

    // 7. Привязываем вершинный и индексный буферы
    auto meshBuffers = meshManager->GetMeshBuffers(uiMeshId);
    VkBuffer vertexBuffers[] = {meshBuffers.vertexBuffer};
    VkDeviceSize offsets[] = {0};
    vkCmdBindVertexBuffers(*vkCommandBuffer, 0, 1, vertexBuffers, offsets);
    vkCmdBindIndexBuffer(*vkCommandBuffer, meshBuffers.indexBuffer, 0, VK_INDEX_TYPE_UINT32);

    // 8. Отрисовываем UI-меш
    vkCmdDrawIndexed(*vkCommandBuffer, meshBuffers.indexCount, 1, 0, 0, 0);
}

const std::vector<RenderGraphResource>& VulkanDrawUINode::GetInputResources() const {
    return m_inputResources;
}

const std::vector<RenderGraphResource>& VulkanDrawUINode::GetOutputResources() const {
    return m_outputResources;
}