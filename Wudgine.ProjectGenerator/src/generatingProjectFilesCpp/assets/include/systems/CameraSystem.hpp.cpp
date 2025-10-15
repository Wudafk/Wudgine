#include <map>
#include <string>

const std::map<std::string, std::string> CameraSystem_hpp = {
    {
        "projectRelativeDirPath", "assets/include/systems/CameraSystem.hpp"
    },
    {
        "content", R"raw(
#pragma once

#include "ECS/System/SystemState.hpp"

#include "Wudgine.Graphics/systems/RenderSystem.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "ECS/System/iSystem.hpp"
#include <glm/gtc/matrix_transform.hpp>

#include "ECS/components/Camera.hpp"

#define GLM_ENABLE_EXPERIMENTAL
#include "glm/gtx/string_cast.hpp"

namespace Wudgine::Graphics {

    class CameraSystem : public ECS::iSystem<
                ECS::Sorting<UpdateInGroup<BeginRenderSystemGroup>, UpdateAfter<RenderSystem>>,
                ECS::Fps<60>,
                ECS::Filter<
                    ECS::With<ECS::Camera, Gameplay::Position, Gameplay::Rotation>
                >
            > {
    public:
        CameraSystem() {}
        SYSTEM_DEPENDENCIES(UpdateInGroup<Wudgine::Graphics::BeginRenderSystemGroup>, UpdateAfter<RenderSystem>)

        void Update(double deltaTime, const ECS::SystemState &systemState,
                    ECS::Entity entity, ECS::Camera &camera, const Gameplay::Position &position, const Gameplay::Rotation &rotation) {

            // 1. Calculate the View Matrix using the quaternion
            // We use glm::toMat4 to convert the quaternion to a rotation matrix.
            // Then, we translate the matrix by the negative camera position.

            // Get the camera's position
            glm::vec3 cameraPos = position.getPosition();

            // // Get the inverse of the rotation quaternion to orient the camera correctly
            // glm::mat4 rotationMatrix = glm::mat4_cast(glm::inverse(rotation.value));
            //
            // // The view matrix is the product of the rotation and translation matrices
            // glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), -cameraPos);

            glm::mat4 view = glm::lookAt(position.getPosition(), glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
            camera.view = view;//rotationMatrix * translationMatrix;

            int width = 1280;
            int height = 720;
            // 2. Calculate the Projection Matrix
            // This can be perspective or orthographic depending on your game's needs
            // Here we assume a perspective projection
            float aspectRatio = static_cast<float>(width) / static_cast<float>(height);
            camera.projection = glm::perspective(glm::radians(camera.fieldOfView), aspectRatio, camera.nearPlane, camera.farPlane);
            // glm::mat4 proj = glm::perspective(glm::radians(45.0f), aspectRatio, 0.1f, 100.0f);
            // // 4. КРИТИЧНОЕ ИСПРАВЛЕНИЕ: Переворачиваем ось Y для Vulkan
            camera.projection[1][1] *= -1;
            // // DEBUG::Log("update cameraView = " + glm::to_string(camera.view) + "; cameraProjection = " + glm::to_string(camera.projection));
            // camera.projection = proj;
            // Add these checks to verify the matrices are valid
            if (glm::determinant(camera.view) == 0.0f) {
                DEBUG::Throw("Camera view matrix is singular!");
            }
            if (glm::determinant(camera.projection) == 0.0f) {
                DEBUG::Throw("Camera projection matrix is singular!");
            }
        }
    };
}

)raw"
    }
};
