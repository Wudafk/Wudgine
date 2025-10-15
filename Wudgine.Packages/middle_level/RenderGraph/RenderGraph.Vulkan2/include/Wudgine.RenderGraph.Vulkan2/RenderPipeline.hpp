#pragma once
#include "VulkanRenderGraph.hpp"
#include <iostream> // Для вывода в лямбдах

// ДОПОЛНЕНО: Вспомогательные типы-заглушки для демонстрации
// namespace glm { using mat4 = float[16]; }
struct Renderable {};

class DeferredRenderPipeline {
public:
    DeferredRenderPipeline() {
        // Описание графа происходит ЗДЕСЬ, один раз при создании объекта
        m_graphDefinition = [](RenderGraphBuilder& builder) {
            // === 1. G-Buffer Pass ===
            // Этот проход записывает данные геометрии в несколько текстур (G-Buffer)
            builder.AddPass("GBuffer")
                .CreateTexture("g_position", VK_FORMAT_R16G16B16A16_SFLOAT)
                .CreateTexture("g_normal", VK_FORMAT_R16G16B16A16_SFLOAT)
                .CreateTexture("g_albedo", VK_FORMAT_R8G8B8A8_UNORM)
                .SetExecuteCallback([](PassContext& ctx){
                    // Достаем данные с "черной доски"
                    const auto& view = ctx.GetGlobalData<glm::mat4>("MainViewMatrix");
                    const auto& proj = ctx.GetGlobalData<glm::mat4>("MainProjectionMatrix");
                    const auto& renderables = ctx.GetGlobalData<std::vector<Renderable>>("OpaqueRenderables");

                    std::cout << "          Drawing " << renderables.size() << " opaque objects to G-Buffer...\n";
                });

            // === 2. Lighting Pass ===
            // Этот проход читает G-Buffer и данные о свете, чтобы рассчитать освещение
            builder.AddPass("Lighting")
                .ReadsTexture("g_position")
                .ReadsTexture("g_normal")
                .ReadsTexture("g_albedo")
                .CreateTexture("lit_scene_color", VK_FORMAT_R16G16B16A16_SFLOAT)
                .SetExecuteCallback([](PassContext& ctx){
                    // Используем G-Buffer как текстуры
                    auto posView = ctx.GetImageView("g_position");
                    auto nrmView = ctx.GetImageView("g_normal");
                    auto albView = ctx.GetImageView("g_albedo");

                    std::cout << "          Calculating lighting using G-Buffer...\n";
                });

            // === 3. Composite Pass ===
            // Этот проход совмещает результат освещения с другими элементами (например, скайбоксом)
            // и записывает финальный результат в изображение цепочки обмена
            builder.AddPass("Composite")
                .ReadsTexture("lit_scene_color")
                .WritesToSwapchain() // Финальный вывод
                .SetExecuteCallback([](PassContext& ctx){
                    auto finalColor = ctx.GetImageView("lit_scene_color");
                    std::cout << "          Compositing final image to swapchain...\n";
                });
        };
    }

    // Метод Execute вызывается каждый кадр
    void Execute(VulkanRenderGraph& renderGraph, VkCommandBuffer cmd, const RenderGraphBlackboard& blackboard) {
        RenderGraphBuilder builder;
        builder.GetBlackboard() = blackboard; // Копируем внешние данные

        // Применяем наше описание к строителю
        m_graphDefinition(builder);

        // Компилируем и выполняем
        renderGraph.CompileAndExecute(builder, cmd);
    }
private:
    std::function<void(RenderGraphBuilder&)> m_graphDefinition;
};