#pragma once

#include <memory>
#include <vector>

#include "RenderPipeline.hpp"
#include "VulkanRenderGraph.hpp"
#include "Wudgine.Render/Renderable.hpp"
#include "Wudgine.Render/UIRenderable.hpp"
#include "ECS/components/Camera.hpp"

namespace Wudgine::RenderGraph {
    // Главный высокоуровневый класс для управления рендерингом.
    // ECS и другие системы работают только с ним.
    class RenderOrchestrator : iRenderOrchestrator {
    public:
        // В конструкторе происходит вся низкоуровневая инициализация Vulkan
        iRenderOrchestrator(/* ... Vulkan device, context, etc ... */);

        ~iRenderOrchestrator();

        // --- Интерфейс для сбора данных (вызывается в течение кадра) ---

        // Начинает новый кадр, очищая списки объектов.
        void BeginFrame();

        // Добавляет обычный объект для рендеринга в текущем кадре.
        void Submit(const Render::Renderable &renderable);

        // Добавляет UI-объект для рендеринга в текущем кадре.
        void Submit(const Render::UIRenderable &uiRenderable);


        // --- Интерфейс для запуска рендеринга (вызывается один раз в конце кадра) ---

        // Главная функция. Собирает все данные, заполняет "черную доску"
        // и выполняет текущий пайплайн рендеринга.
        void RenderFrame(const ECS::Camera &camera);

    private:
        // --- Внутренние данные, скрытые от пользователя ---

        // Низкоуровневый исполнитель графа (Vulkan-зависимый)
        std::unique_ptr<VulkanRenderGraph> m_vulkanRenderGraph;

        // Конкретный пайплайн рендеринга, который мы используем
        std::unique_ptr<DeferredRenderPipeline> m_deferredPipeline;
        // std::unique_ptr<Render::ForwardRenderPipeline> m_forwardPipeline; // Мог бы быть и другой

        // Списки объектов, собранные за текущий кадр
        std::vector<Render::Renderable> m_frameOpaqueRenderables;
        std::vector<Render::UIRenderable> m_frameUIRenderables;

        // Заглушка для VkCommandBuffer
        void *m_dummyCommandBuffer;
    };
}
