#pragma once

#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include "Wudgine.RenderGraph/iRenderGraph.hpp" // Включаем нашу новую структуру
#include <vector>
#include <ECS/Entity/Entity.hpp>

#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "ECS/System/iSystem.hpp"
#include "Wudgine.Graphics/components/MeshRenderer.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;
    using namespace ECS;

    class RenderSystem : public iSystem<Sorting<UpdateInGroup<DrawRenderSystemGroup>>, Filter<With<Gameplay::MeshRenderer, Gameplay::Position, Gameplay::Rotation>>, Constructor<Wudgine::RenderGraph::iRenderGraph>> {
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<DrawRenderSystemGroup>)

        RenderSystem(std::shared_ptr<iRenderGraph> p_render) : m_render(
                std::move(p_render)) {}
        // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::RenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, const Gameplay::MeshRenderer &meshRenderer, const Gameplay::Position &position, const Gameplay::Rotation &rotation) {
            glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(position.x, position.y, position.z));

            // 2. Create a rotation matrix from the Rotation component
            //    We use the component's data to orient the object.
            glm::mat4 rotationMatrix = glm::mat4(rotation.value);

            // 3. Combine the transformations
            //    The order is important: scale -> rotate -> translate.
            //    Since you don't have a scale component here, it's just rotation then translation.
            glm::mat4 finalTransform = translationMatrix * rotationMatrix;

            // 4. Add the node to the render graph
            m_render->Submit(Renderable{
                meshRenderer.meshId,
                meshRenderer.materialId,
                finalTransform
            });


//             static auto startTime = std::chrono::high_resolution_clock::now();
//             auto currentTime = std::chrono::high_resolution_clock::now();
//             float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();
//
//                 // Установка радиуса вращения и скорости.
//                 float radius = 2.0f; // Радиус орбиты
//                 float speed = 1.0f;  // Скорость вращения
//
//                 // 1. Вычисляем координаты для движения по кругу (смещение).
//                 float orbit_x = radius * cos(time * speed);
//                 float orbit_y = radius * sin(time * speed);
//
//                 // 2. Создаем матрицу трансляции для смещения.
//                 // Обратите внимание: мы используем орбитальные координаты для X и Y,
//                 // а исходное положение по Z берем из renderable.transform.
// //            glm::mat4 orbitTranslation = glm::translate(glm::mat4(1.0f), glm::vec3(orbit_x, orbit_y, renderable.transform[3][2]));
//                 glm::mat4 orbitTranslation = glm::translate(glm::mat4(1.0f),
//                                                             glm::vec3(orbit_x, orbit_y, renderable.transform[3][2]));
//
//
//                 glm::mat4 rotationMatrix = glm::rotate(
//                         glm::mat4(1.0f),
//                         time * glm::radians(90.0f),
//                         glm::vec3(1.0f, 1.0f, 1.0f) // Вращение вокруг оси Y
//                 );
//
// //            glm::mat4 finalTransform = renderable.transform * rotationMatrix;
//                 // 4. Комбинируем все трансформации. Порядок важен:
//                 // Сначала применяем вращение объекта, затем его собственное
//                 // смещение, а потом орбитальную трансляцию.
//                 // glm::mat4 finalTransform = orbitTranslation * (renderable.transform * rotationMatrix);
//                 // Или, если упростить, можно сразу комбинировать:
//                 glm::mat4 finalTransform = renderable.transform * orbitTranslation * rotationMatrix;
// //            glm::mat4 finalTransform = renderable.transform * orbitTranslation;
//
//                 m_renderGraph->AddNode(Renderable{
//                         renderable.meshId,
//                         renderable.materialId,
//                         finalTransform
//                 });
        }
    private:
        std::shared_ptr<iRenderGraph> m_render;
    };

}

