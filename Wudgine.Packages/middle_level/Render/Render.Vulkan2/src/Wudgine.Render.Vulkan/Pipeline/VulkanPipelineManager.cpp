#include "Wudgine.Render.Vulkan/Pipeline/VulkanPipelineManager.hpp"
#include "Wudgine.Render.Vulkan/Shader/VulkanShaderModule.hpp"
#include "Wudgine.Asset.Shader/Types/ShaderAsset.hpp"
#include "Debug/Debug.hpp"
#include <iostream>

using namespace Wudgine::Render::Vulkan;
using namespace Wudgine::Asset;
using namespace Wudgine::Asset::Shader;

VulkanPipelineManager::VulkanPipelineManager(
        std::shared_ptr<Wu::DI::OpaqueHandle<VkDevice>> device,
        std::shared_ptr<Wu::DI::OpaqueHandle<VkRenderPass>> renderPass,
        std::shared_ptr<Wudgine::Asset::AssetRegistry> assetRegistry,
        std::shared_ptr<const Wu::DI::OpaqueHandle<VkExtent2D>> extent
) :
        m_device(device),
        m_renderPass(renderPass),
        m_assetRegistry(assetRegistry),
        m_extent(extent),
        m_builder(device, renderPass) {
}

VulkanPipelineManager::~VulkanPipelineManager() {
    for (auto const &[key, pipeline]: m_pipelineCache) {
        vkDestroyPipeline(m_device->handle, pipeline, nullptr);
    }
    for (auto const &[key, layout]: m_pipelineLayoutCache) {
        vkDestroyPipelineLayout(m_device->handle, layout, nullptr);
    }
}

VkPipeline VulkanPipelineManager::getPipeline(const PipelineConfiguration &config, VkPipelineLayout pipelineLayout, VkRenderPass renderPass) {
    DEBUG::Log("1 getPipeline ");

    // 1. Проверяем кэш с использованием нового ключа
    PipelineCacheKey key = {config, pipelineLayout, renderPass};
    auto it = m_pipelineCache.find(key);
    if (it != m_pipelineCache.end()) {
        return it->second;
    }
    DEBUG::Log("2 getPipeline ");

    // 2. Загружаем шейдеры
    auto vertShaderAsset = m_assetRegistry->TryGetFromCache<ShaderAsset>(config.vertShaderGUID);
    DEBUG::Log("3 getPipeline ");

    auto fragShaderAsset = m_assetRegistry->TryGetFromCache<ShaderAsset>(config.fragShaderGUID);
    DEBUG::Log("4 getPipeline ");

    // Обработка ошибок, если ассеты не найдены
    if (!vertShaderAsset || !fragShaderAsset) {
        throw std::runtime_error("Failed to find shader assets for pipeline!");
    }

    VulkanShaderModule vertShaderModule(m_device->handle, vertShaderAsset->GetCode());
    VulkanShaderModule fragShaderModule(m_device->handle, fragShaderAsset->GetCode());

    // 3. Собираем пайплайн с помощью билдера
    VkPipeline newPipeline = m_builder
            .setShaders(
                    static_cast<VkShaderModule>(vertShaderModule.GetNativeHandle()),
                    static_cast<VkShaderModule>(fragShaderModule.GetNativeHandle())
            )
            .setRasterizer(
                    VK_POLYGON_MODE_FILL,
                    config.doubleSided ? VK_CULL_MODE_NONE : VK_CULL_MODE_BACK_BIT,
                    VK_FRONT_FACE_COUNTER_CLOCKWISE
            )
            .setDepthState(config.depthTestEnable, config.depthWriteEnable, config.depthCompareOp)
            .setColorBlendState(config.alphaBlending, VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA)
            .setUI(config.isUI)
            .build(pipelineLayout, m_extent->handle, renderPass);

    // 4. Добавляем новый пайплайн в кэш
    m_pipelineCache[key] = newPipeline;

    return newPipeline;
}

// ✅ Метод для получения или создания PipelineLayout
VkPipelineLayout VulkanPipelineManager::getPipelineLayout(VkDescriptorSetLayout descriptorSetLayout) {
    auto it = m_pipelineLayoutCache.find(descriptorSetLayout);
    if (it != m_pipelineLayoutCache.end()) {
        return it->second;
    }

    VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
    pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
    pipelineLayoutInfo.setLayoutCount = 1;
    pipelineLayoutInfo.pSetLayouts = &descriptorSetLayout;

    VkPipelineLayout newLayout;
    if (vkCreatePipelineLayout(m_device->handle, &pipelineLayoutInfo, nullptr, &newLayout) != VK_SUCCESS) {
        throw std::runtime_error("failed to create pipeline layout!");
    }

    m_pipelineLayoutCache[descriptorSetLayout] = newLayout;
    return newLayout;
}