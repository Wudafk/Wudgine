#pragma once

#include "vulkan/vulkan_core.h"
#include "Wudgine.Math/Math.hpp"

namespace Wudgine::RenderGraph {

// Контекст для выполнения нод рендеринга.
// Этот класс спроектирован как API-независимый.
    class RenderGraphContext {
    public:
        // Этот указатель может быть VkCommandBuffer, ID3D12GraphicsCommandList и т.д.
        void *commandBuffer;
        // Указатель на абстрактный рендерер, через который ноды могут получать доступ
        // к API-специфичным менеджерам ресурсов.
        void *renderer;
        uint32_t objectIndex;
        void *descriptorPool;
        uint32_t currentFrame;
        // ✅ Добавляем глобальные матрицы
        Math::mat4 viewMatrix;
//        Math::mat4 projectionMatrix;
        Math::mat4 perspectiveProjectionMatrix;
        Math::mat4 orthographicProjectionMatrix;

        VkRenderPass renderPass;
    };

}
