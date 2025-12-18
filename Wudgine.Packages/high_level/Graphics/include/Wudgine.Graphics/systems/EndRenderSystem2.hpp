// #pragma once
//
// #include "ECS/System/iSystem.hpp"
// #include "Wudgine.Render/iRenderer.hpp"
// #include "Wudgine.RenderGraph/iRenderGraph.hpp"
// #include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
// #include <vector>
// #include <ECS/Entity/EntityManager.hpp>
// #include <ECS/System/SystemState.hpp>
//
// #include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"
// #include "Wudgine.Graphics/components/Viewport.hpp"
// #include "Wudgine.Graphics/components/ViewportCameraTarget.hpp"
//
// namespace Wudgine::Graphics {
//     using namespace Wudgine::Render;
//     using namespace Wudgine::RenderGraph;
//
//     class EndRenderSystem : public iSystem<Sorting<UpdateInGroup<EndRenderSystemGroup>>, Filter<With<Wudgine::Graphics::Viewport, Wudgine::Graphics::ViewportCameraTarget>>, Constructor<Wudgine::RenderGraph::iRenderGraph>> {
//     public:
//         // SYSTEM_DEPENDENCIES(UpdateInGroup<EndRenderSystemGroup>)
//
//         explicit EndRenderSystem(
//             // std::shared_ptr<iRenderer> p_renderer,
//             std::shared_ptr<iRenderGraph> p_render)
//                 :
//         // m_renderer(std::move(p_renderer)),
//         m_render(std::move(p_render)) {}
//         // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::EndRenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);
//
//         void Update(double deltaTime, const SystemState &systemState, Entity entity, Wudgine::Graphics::Viewport& viewport , const Wudgine::Graphics::ViewportCameraTarget& target) {
//             _w();
//
//             //Wudgine::Graphics::Viewport viewport;
//             /*
//             viewport.x = 0.3;//.3;//0.4;
//             viewport.y = 0.3;//.3;//0.4;
//             viewport.width = 0.4;//.3;//0.3;
//             viewport.height = 0.4;//.3;//0.3;
//             */
//
//             // 1. Пытаемся получить компонент Camera из ЦЕЛЕВОЙ сущности
//             if (!systemState.entityManager.hasComponent<ECS::Camera>(target.targetEntity)) {
//                 return; // Ссылка ведет на сущность без камеры
//             }
//
//             const auto& camera = systemState.entityManager.getComponent<ECS::Camera>(target.targetEntity);
//
//             std::cout << "viewport.y = " << viewport.y << std::endl;
//             auto speed = 0.1;
//             if (viewport.side) {
//                 viewport.y += speed * deltaTime;
//             } else {
//                 viewport.y -= speed * deltaTime;
//             }
//
//             if (viewport.y >= 0.5) {
//                 viewport.side = false;
//             } else
//             if (viewport.y <= 0) {
//                 viewport.side = true;
//             }
//
//             // _w(m_render->CompileAndExecute(m_renderer, camera));
//             // Формируем вектор (x, y, w, h)
//             glm::vec4 viewRect = {viewport.x, viewport.y, viewport.width, viewport.height};
//
//             // Рендерим камеру в указанную область
//             //m_render->RenderFrame(camera, viewRect);
//             m_render->ExecuteViewportRender(viewport, &camera, nullptr);
//         }
//
//     private:
//         // std::shared_ptr<iRenderer> m_renderer;
//         std::shared_ptr<iRenderGraph> m_render;
//     };
//
// }
