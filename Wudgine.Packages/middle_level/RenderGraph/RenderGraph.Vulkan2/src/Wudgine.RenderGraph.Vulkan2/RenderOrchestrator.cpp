#include "Wudgine.RenderGraph.Vulkan2/RenderOrchestrator.hpp"

// Включаем наши реализации и типы
#include "Wudgine.RenderGraph.Vulkan2/VulkanRenderGraph.hpp"      // Наш Vulkan-бэкенд
#include "Wudgine.RenderGraph.Vulkan2/RenderPipeline.hpp"         // Наш Deferred пайплайн
#include "ECS/components/Camera.hpp"             // Определение камеры
#include "Wudgine.Render/Renderable.hpp"             // Определения Renderable/UIRenderable
#include "vulkan/vulkan_core.h"

// Заглушки для примера
namespace Wudgine::Render {
    // В реальном проекте эти структуры будут содержать меши, материалы и т.д.
    // struct Renderable {};
    // struct UIRenderable {};
}
namespace Wudgine::ECS {
    // class Camera {
    // public:
    //     glm::mat4 GetViewMatrix() const { return {}; }
    //     glm::mat4 GetProjectionMatrix() const { return {}; }
    // };
}

namespace Wudgine::RenderGraph {

RenderOrchestrator::RenderOrchestrator() {
    // Здесь происходит реальная инициализация Vulkan:
    // создание VkDevice, получение очередей и т.д.
    void* dummyDevice = (void*)0x1;
    m_dummyCommandBuffer = (void*)0x2;

    // Создаем наши низкоуровневые объекты
    m_vulkanRenderGraph = std::make_unique<Render::VulkanRenderGraph>((VkDevice)dummyDevice);
    m_deferredPipeline = std::make_unique<Render::DeferredRenderPipeline>();
}

RenderOrchestrator::~RenderOrchestrator() = default;

void RenderOrchestrator::BeginFrame() {
    // Очищаем векторы перед сбором объектов для нового кадра
    m_frameOpaqueRenderables.clear();
    m_frameUIRenderables.clear();
}

void RenderOrchestrator::Submit(const Render::Renderable& renderable) {
    m_frameOpaqueRenderables.push_back(renderable);
}

void RenderOrchestrator::Submit(const Render::UIRenderable& uiRenderable) {
    m_frameUIRenderables.push_back(uiRenderable);
}

void RenderOrchestrator::RenderFrame(const ECS::Camera& camera) {
    // ЭТО КЛЮЧЕВОЙ МОМЕНТ!
    // Мы создаем "черную доску" и заполняем ее данными,
    // собранными за кадр.

    RenderGraphBlackboard blackboard;

    // 1. Помещаем данные камеры
    blackboard.Set("MainViewMatrix", camera.GetViewMatrix());
    blackboard.Set("MainProjectionMatrix", camera.GetProjectionMatrix());

    // 2. Помещаем списки объектов
    // Важно: мы передаем по константной ссылке, чтобы избежать копирования векторов.
    blackboard.Set("OpaqueRenderables", std::cref(m_frameOpaqueRenderables));
    blackboard.Set("UIRenderables", std::cref(m_frameUIRenderables));

    // 3. Запускаем выполнение всего пайплайна рендеринга
    // Пайплайн сам внутри себя соберет RenderGraphBuilder,
    // скопирует blackboard и вызовет CompileAndExecute.
    m_deferredPipeline->Execute(*m_vulkanRenderGraph, (VkCommandBuffer)m_dummyCommandBuffer, blackboard);
}

}