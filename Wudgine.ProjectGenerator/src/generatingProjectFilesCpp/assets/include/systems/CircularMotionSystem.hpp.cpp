#include <map>
#include <string>

const std::map<std::string, std::string> CircularMotionSystem_hpp = {
    {
        "projectRelativeDirPath", "assets/include/systems/CircularMotionSystem.hpp"
    },
    {
        "content", R"raw(
#pragma once

#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include "Wudgine.RenderGraph/iRenderGraph.hpp" // Включаем нашу новую структуру
#include <vector>

#include "Wudgine.Graphics/systems/RenderSystem.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "Wudgine.Graphics/components/CircularMotion.hpp"
#include <glm/gtx/rotate_vector.hpp>

#include "Wudgine.Graphics/components/CircularMotionProcessComponent.hpp"

namespace Wudgine::Graphics {
    class CircularMotionSystem : public iSystem<Filter<With<Gameplay::CircularMotion, Gameplay::CircularMotionProcessComponent, Gameplay::Position>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<DrawRenderSystemGroup>, UpdateBefore<RenderSystem>)

        CircularMotionSystem() {
        }

        void Update(double deltaTime, const SystemState &systemState, Entity entity,
        const Gameplay::CircularMotion &circularMotion,
        Gameplay::CircularMotionProcessComponent &circularMotionProcessComponent,
        Gameplay::Position &position) {
            static auto startTime = std::chrono::high_resolution_clock::now();
            auto currentTime = std::chrono::high_resolution_clock::now();
            float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

            // // 3. Используйте данные из CircularMotion для центра вращения.
            // float radius = 2.0f; // Радиус орбиты
            // float speed = -1.0f; // Скорость вращения
            // if (circularMotion.clockwise) {
            //     speed *= -1;
            // }
            //
            // // 4. Вычисляем координаты для движения по кругу относительно point.
            // float orbit_x = circularMotion.center.x + radius * cos(time * speed);
            // float orbit_y = circularMotion.center.y + radius * sin(time * speed);
            //
            // // 5. Обновляем координаты компонента Position.
            // //    Это - ключевой шаг. Вы меняете данные в буфере ECS.
            // position.x = orbit_x;
            // position.y = orbit_y;

            // Step 1: Initialize the initialVector if it's the first run
            if (circularMotionProcessComponent.initialVector == glm::vec3(0.0f)) {
                // Determine a vector perpendicular to the axis of rotation
                glm::vec3 perpendicularVector;

                // If axis is parallel to Z, pick a perpendicular vector on the XY plane
                if (glm::abs(circularMotion.axis.z) > 0.9f) {
                    perpendicularVector = glm::vec3(circularMotion.radius, 0.0f, 0.0f);
                }
                // Otherwise, calculate a perpendicular vector using the cross product
                else {
                    perpendicularVector = glm::cross(circularMotion.axis, glm::vec3(0.0f, 0.0f, 1.0f));
                    perpendicularVector = glm::normalize(perpendicularVector) * circularMotion.radius;
                }
                circularMotionProcessComponent.initialVector = perpendicularVector;
            }

            // Step 2: Update the angle
            float& currentAngle = circularMotionProcessComponent.currentAngle;
            auto angleDelta = static_cast<float>(deltaTime) * circularMotion.speed;

            if (circularMotion.clockwise) {
                currentAngle += angleDelta;
            } else {
                currentAngle -= angleDelta;
            }

            // Step 3: Rotate the initial vector
            glm::vec3 axis = glm::normalize(circularMotion.axis);
            glm::vec3 rotated_vec = glm::rotate(circularMotionProcessComponent.initialVector, currentAngle, axis);

            // Step 4: Update the position
            auto pos = circularMotion.center + rotated_vec;
            position.x = pos.x;
            position.y = pos.y;
            position.z = pos.z;

            // DEBUG::Info("Camera changed position = " + glm::to_string(position.getPosition()));
            // DEBUG::Info("Camera changed circularMotionProcessComponent.initialVector = " + glm::to_string(circularMotionProcessComponent.initialVector));
            // DEBUG::Info("Camera changed angleDelta = " + std::to_string(angleDelta));
            // DEBUG::Info("Camera changed currentAngle = " + std::to_string(currentAngle));
            // DEBUG::Info("Camera changed rotated_vec = " + glm::to_string(rotated_vec));
        }

    private:
    };
}

// CONSTRUCTOR_ARGS(Wudgine::Graphics::RenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

)raw"
    }
};
