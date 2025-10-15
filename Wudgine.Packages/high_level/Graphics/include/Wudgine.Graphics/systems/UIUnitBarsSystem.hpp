#pragma once

#include "ECS/api/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "ECS/Entity/EntityQuery.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include "Wudgine.RenderGraph/iRenderGraph.hpp" // Включаем нашу новую структуру
#include <vector>
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class UIUnitBarsSystem : public iSystem<> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<DrawRenderSystemGroup>)

        UIUnitBarsSystem(std::shared_ptr<iRenderer> p_renderer, std::shared_ptr<iRenderGraph> p_renderGraph) : m_renderer(
                std::move(p_renderer)), m_renderGraph(std::move(p_renderGraph)) {}

        void Update(double deltaTime, const SystemState &systemState) {
            auto query = EntityQuery(systemState.entityManager.registry)
                .With<Renderable>()
    //                .Each([&](entt::entity entity, Renderable &r) {
    //
    //                })
                .Build();


            static auto startTime = std::chrono::high_resolution_clock::now();
            auto currentTime = std::chrono::high_resolution_clock::now();
            float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

                // Установка радиуса вращения и скорости.
                float radius = 2.0f; // Радиус орбиты
                float speed = 1.0f;  // Скорость вращения

                // 1. Вычисляем координаты для движения по кругу (смещение).
                float orbit_x = radius * cos(time * speed);
                float orbit_y = radius * sin(time * speed);

                // 2. Создаем матрицу трансляции для смещения.
                // Обратите внимание: мы используем орбитальные координаты для X и Y,
                // а исходное положение по Z берем из renderable.transform.
//            glm::mat4 orbitTranslation = glm::translate(glm::mat4(1.0f), glm::vec3(orbit_x, orbit_y, renderable.transform[3][2]));
                glm::mat4 orbitTranslation = glm::translate(glm::mat4(1.0f),
                                                            glm::vec3(orbit_x, orbit_y, renderable.transform[3][2]));


                glm::mat4 rotationMatrix = glm::rotate(
                        glm::mat4(1.0f),
                        time * glm::radians(90.0f),
                        glm::vec3(1.0f, 1.0f, 1.0f) // Вращение вокруг оси Y
                );

//            glm::mat4 finalTransform = renderable.transform * rotationMatrix;
                // 4. Комбинируем все трансформации. Порядок важен:
                // Сначала применяем вращение объекта, затем его собственное
                // смещение, а потом орбитальную трансляцию.
                // glm::mat4 finalTransform = orbitTranslation * (renderable.transform * rotationMatrix);
                // Или, если упростить, можно сразу комбинировать:
                glm::mat4 finalTransform = renderable.transform * orbitTranslation * rotationMatrix;
//            glm::mat4 finalTransform = renderable.transform * orbitTranslation;

                m_renderGraph->AddNode(Renderable{
                        renderable.meshId,
                        renderable.materialId,
                        finalTransform
                });
        }
    private:
        std::shared_ptr<iRenderer> m_renderer;
        std::shared_ptr<iRenderGraph> m_renderGraph;
    };

}

CONSTRUCTOR_ARGS(Wudgine::Graphics::RenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);
