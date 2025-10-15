#pragma once

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>
#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemState.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.Render/Renderable.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include <vector>

#include "RenderSystem.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
#include "ECS/System/iSystem.hpp"
#include "Wudgine.Graphics/components/AngularVelocity.hpp"
#include "Wudgine.Graphics/components/CircularMotion.hpp"
#include "ECS/Entity/EntityView.hpp"
#include <memory>
#include <glm/gtc/matrix_transform.hpp>

#include "ECS/components/RectTransform.hpp"
#include "ECS/components/WorldCamera.hpp"
#include "Gameplay/components/ScreenPosition.hpp"
#include "ECS/Entity/EntityManager.hpp"

// Предполагаемые структуры, так как они не были предоставлены
namespace Wudgine::Graphics {


    class iWindowMock {
    public:
        int width = 1280;
        int height = 720;
    };
}

namespace Wudgine::Graphics {

    class WorldToScreenSystem : public ECS::iSystem<
                ECS::Sorting<UpdateInGroup<DrawRenderSystemGroup>, UpdateBefore<RenderSystem>>,
                ECS::Fps<60>,
                ECS::Filter<
                    ECS::With<Gameplay::Position, Gameplay::ScreenPosition>
                >
            > {
    private:
        using _cameraQueryFilter = ECS::Filter<
            ECS::With<WorldCamera, Camera, Gameplay::Position>
        >;

        std::shared_ptr<iWindowMock> m_window = std::make_shared<iWindowMock>();

    public:
        WorldToScreenSystem() {}
        SYSTEM_DEPENDENCIES(UpdateInGroup<Wudgine::Graphics::DrawRenderSystemGroup>, UpdateBefore<RenderSystem>)


        void Update(double deltaTime, const ECS::SystemState &systemState,
                    ECS::Entity entity, const Gameplay::Position &position
                    , Gameplay::ScreenPosition &screenPosition
                    ) {
            _w();
            ECS::EntityView<
                _cameraQueryFilter
            > cameraEntityView(systemState.entityManagerPtr);

            glm::mat4 cameraView;
            glm::mat4 cameraProjection;
            _w();

            // Итерируем по всем камерам (предполагаем, что она одна)
            cameraEntityView.Each([&](const Entity entity, const WorldCamera &worldCamera, const Camera &camera, const Gameplay::Position &position) {
                // DEBUG::Log("OK da");
                // Получаем уже обновленные матрицы из компонента камеры
                cameraView = camera.view;
                cameraProjection = camera.projection;
            });
            _w();

                // DEBUG::Log("cameraView = " + glm::to_string(cameraView) + "; cameraProjection = " + glm::to_string(cameraProjection));


            int screenWidth = 1280;//_w(m_window->width);
            int screenHeight = 720;//m_window->height;

            glm::mat4 modelMatrix = glm::mat4(1.0f);
            _w();

            // Выполняем преобразование с использованием полученных матриц
            glm::vec2 screenPos = ProjectToScreen(
                position.getPosition(),
                modelMatrix,
                cameraView,
                cameraProjection,
                screenWidth,
                screenHeight
            );
            _w();

            // Обновляем компонент RectTransform
            screenPosition.x = screenPos.x;
            screenPosition.y = screenPos.y;
            _w();
            // DEBUG::Info("OKEY!! position.x = " + std::to_string(position.x) + ", y = " + std::to_string(position.y) + "; screenPos.x = " + std::to_string(screenPos.x) + ", y = " + std::to_string(screenPos.y));
        }

    private:



        // Функция для преобразования 3D-координат в 2D-координаты экрана
        glm::vec2 ProjectToScreen(const glm::vec3 &worldPos, const glm::mat4 &model,
                                  const glm::mat4 &view, const glm::mat4 &projection,
                                  int screenWidth, int screenHeight) {

            // Log the input matrices to check their values
            // DEBUG::Log("View Matrix:");
            // DEBUG::Log(glm::to_string(view)); // You may need to include <glm/gtx/string_cast.hpp>
            // DEBUG::Log("Projection Matrix:");
            // DEBUG::Log(glm::to_string(projection));

            glm::mat4 projection_ = projection;
            projection_[1][1] *= -1;


            glm::mat4 MVP = projection_ * view * model;

            // Check if MVP is valid
            if (glm::determinant(MVP) == 0.0f) {
                DEBUG::Throw("ERROR: MVP matrix is singular!");
            }

            glm::vec4 clipSpacePos = MVP * glm::vec4(worldPos, 1.0f);

            // LOG THE W COMPONENT! This is the most critical part.
            // DEBUG::Log("clipSpacePos.w = " + std::to_string(clipSpacePos.w));

            // The defensive check is crucial here
            if (clipSpacePos.w == 0.0f || std::abs(clipSpacePos.w) < glm::epsilon<float>()) {
                DEBUG::Throw("CRITICAL ERROR: Division by zero or near-zero in perspective division!");
                return glm::vec2(NAN, NAN);
            }

            glm::vec3 ndcPos = glm::vec3(clipSpacePos) / clipSpacePos.w;

            // Log the normalized device coordinates

            float screenX = (ndcPos.x + 1.0f) / 2.0f * screenWidth;
            float screenY = (1.0f - ndcPos.y) / 2.0f * screenHeight;
            // DEBUG::Info("1 testcheck: worldPos = " + glm::to_string(worldPos));
            // DEBUG::Info("2 testcheck: clipSpacePos = " + glm::to_string(clipSpacePos));
            // DEBUG::Info("3 testcheck: ndcPos = " + glm::to_string(ndcPos));
            // DEBUG::Info("4 testcheck: screenY = " + std::to_string(screenY));

            return glm::vec2(screenX, screenY);
        }
    };
}