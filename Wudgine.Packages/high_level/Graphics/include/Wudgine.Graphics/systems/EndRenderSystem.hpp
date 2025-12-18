#pragma once

#include "ECS/System/iSystem.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include <ECS/Entity/EntityManager.hpp>
#include <ECS/System/SystemState.hpp>

#include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"
#include "Wudgine.Graphics/components/Viewport.hpp"
#include "Wudgine.Graphics/components/WebView.hpp"
#include "Wudgine.Graphics/components/ViewportCameraTarget.hpp"
#include "Wudgine.Graphics/components/ViewportWebViewTarget.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class EndRenderSystem : public iSystem<Sorting<UpdateInGroup<EndRenderSystemGroup> >, Filter<With<
                Wudgine::Graphics::Viewport> >, Constructor<
                Wudgine::RenderGraph::iRenderGraph> > {
    public:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<EndRenderSystemGroup>)

        explicit EndRenderSystem(
            // std::shared_ptr<iRenderer> p_renderer,
            std::shared_ptr<iRenderGraph> p_render)
            :
            // m_renderer(std::move(p_renderer)),
            m_render(std::move(p_render)) {
        }

        // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::EndRenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

        void Update(double deltaTime, const SystemState &systemState, Entity entity,
                    Wudgine::Graphics::Viewport &viewport) {
            _w();

            //Wudgine::Graphics::Viewport viewport;
            /*
            viewport.x = 0.3;//.3;//0.4;
            viewport.y = 0.3;//.3;//0.4;
            viewport.width = 0.4;//.3;//0.3;
            viewport.height = 0.4;//.3;//0.3;
            */

            // Определяем, ЧТО будем рисовать в этом Viewport'е
            bool has3D = systemState.entityManager.hasComponent<Wudgine::Graphics::ViewportCameraTarget>(entity);

            bool has2D = systemState.entityManager.hasComponent<Wudgine::Graphics::ViewportWebViewTarget>(entity);

            if (!has3D && !has2D) return; // Нечего рисовать

            Camera *camera = nullptr;
            WebView *webView = nullptr;


            // 1. Пытаемся получить компонент Camera из ЦЕЛЕВОЙ сущности
            if (has3D) {
                ViewportCameraTarget viewportCameraTarget = systemState.entityManager.getComponent<
                    Wudgine::Graphics::ViewportCameraTarget>(entity);
                if (!systemState.entityManager.hasComponent<ECS::Camera>(viewportCameraTarget.targetEntity)) {
                    return; // Ссылка ведет на сущность без Camera
                } else {
                    camera = &systemState.entityManager.getComponent<ECS::Camera>(viewportCameraTarget.targetEntity);
                }
            }

            if (has2D) {
                ViewportWebViewTarget viewportWebViewTarget = systemState.entityManager.getComponent<
                    Wudgine::Graphics::ViewportWebViewTarget>(entity);
                if (!systemState.entityManager.hasComponent<Graphics::WebView>(viewportWebViewTarget.targetEntity)) {
                    return; // Ссылка ведет на сущность без WebView
                } else {
                    webView = &systemState.entityManager.getComponent<Graphics::WebView>(viewportWebViewTarget.targetEntity);
                }
            }

            // if (webView) {
            //     webView = nullptr;
            // }

            auto speed = 0.1;
            if (viewport.side) {
                viewport.y += speed * deltaTime;
            } else {
                viewport.y -= speed * deltaTime;
            }

            if (viewport.y >= 0.5) {
                viewport.side = false;
            } else if (viewport.y <= 0) {
                viewport.side = true;
            }

            // Рендерим камеру в указанную область
            m_render->ExecuteViewportRender(viewport, camera, webView);

            // glm::vec4 viewRect = {viewport.x, viewport.y, viewport.width, viewport.height};
            // m_render->RenderFrame(*camera, viewport);
        }

    private:
        // std::shared_ptr<iRenderer> m_renderer;
        std::shared_ptr<iRenderGraph> m_render;
    };
}
