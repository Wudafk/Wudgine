#pragma once

#include "Wudgine.Render.Vulkan/VulkanTypes.hpp"
#include <string>
#include <functional> // Для std::hash
#include "Wudgine.Asset/AssetGUID.hpp"

// Эта структура определяет уникальные свойства пайплайна.
// Все поля, которые влияют на состояние рендеринга, должны быть здесь.
struct PipelineConfiguration {
    // Шейдеры

    Wudgine::Asset::AssetGUID vertShaderGUID;
    Wudgine::Asset::AssetGUID fragShaderGUID;

    // Состояние Blending (прозрачность)
    bool alphaBlending = false;
    bool isUI = false;

    bool multisamplingEnabled = true; // MSAA

    // Состояние Rasterizer (каллинг)
    bool doubleSided = false;

    // Состояние Depth Test
    bool depthTestEnable = true;
    bool depthWriteEnable = true;
    VkCompareOp depthCompareOp = VK_COMPARE_OP_LESS;

    // Добавьте другие состояния по мере необходимости
    // (например, polygonMode, multisampling, push constants)

    // Оператор сравнения для использования в std::map или unordered_map
    bool operator==(const PipelineConfiguration& other) const {
        return (vertShaderGUID == other.vertShaderGUID &&
                fragShaderGUID == other.fragShaderGUID &&
                alphaBlending == other.alphaBlending &&
                doubleSided == other.doubleSided &&
                depthTestEnable == other.depthTestEnable &&
                depthWriteEnable == other.depthWriteEnable &&
                depthCompareOp == other.depthCompareOp &&
                isUI == other.isUI);
    }
};

// Вспомогательный класс для хеширования, необходимый для std::unordered_map
struct PipelineConfigurationHasher {
    std::size_t operator()(const PipelineConfiguration& k) const {
        std::size_t h = 0;
        h ^= std::hash<Wudgine::Asset::AssetGUID>{}(k.vertShaderGUID) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<Wudgine::Asset::AssetGUID>{}(k.fragShaderGUID) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<bool>{}(k.alphaBlending) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<bool>{}(k.doubleSided) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<bool>{}(k.depthTestEnable) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<bool>{}(k.depthWriteEnable) + 0x9e3779b9 + (h << 6) + (h >> 2);
        h ^= std::hash<int>{}(static_cast<int>(k.depthCompareOp)) + 0x9e3779b9 + (h << 6) + (h >> 2);
        return h;
    }
};