#pragma once

#include "ECS/System/iSystem.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include <ECS/Entity/EntityManager.hpp>
#include <ECS/System/SystemState.hpp>
#include <Wudgine.Render/iTextureManager.hpp>
#include <Wudgine.Window/iWindow.hpp>

#include "WebViewSystem.hpp"
#include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"
#include "Wudgine.Graphics/components/Viewport.hpp"
#include "Wudgine.Graphics/components/ViewportCameraTarget.hpp"
#include "Wudgine.Graphics/components/ViewportWebViewTarget.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class EndRenderSystem : public iSystem<Sorting<UpdateInGroup<EndRenderSystemGroup> >,
                Filter<
                    // With<Wudgine::Graphics::Viewport>
                >, Constructor<
                    Wudgine::RenderGraph::iRenderGraph
                    , Wudgine::Render::iTextureManager
                    , Wudgine::Window::iWindow
                >
            > {
    public:
        explicit EndRenderSystem(
            std::shared_ptr<iRenderGraph> p_render,
            std::shared_ptr<iTextureManager> p_textureManager,
            std::shared_ptr<Wudgine::Window::iWindow> p_window
        )
            : m_render(std::move(p_render))
              , m_textureManager(std::move(p_textureManager))
              , m_window(std::move(p_window)) {
        }

        void Update(double deltaTime, const SystemState &systemState) {
            // 1. Получаем доступ к реестру EnTT (EntityManager обычно оборачивает его)
            auto registry = systemState.entityManager.getRegistry(); // Предположим, есть доступ

            // 2. Сортируем компоненты Viewport по zIndex
            // Это очень быстро, если данные почти отсортированы
            registry->sort<Wudgine::Graphics::Viewport>([](const auto &lhs, const auto &rhs) {
                return lhs.zIndex < rhs.zIndex;
            });

            // 3. Теперь, когда мы создаем view, сущности будут идти в правильном порядке!
            auto view = registry->view<Wudgine::Graphics::Viewport>();

            std::string zIndexStrAll = "";

            // EnTT гарантирует, что итерация по view после sort<T>
            // будет следовать порядку сортировки, ЕСЛИ используется простая итерация
            for (auto viewportEntity: view) {
                auto &viewport = view.get<Wudgine::Graphics::Viewport>(viewportEntity);

                zIndexStrAll += ";" + std::to_string(viewport.zIndex);

                //Wudgine::Graphics::Viewport viewport;
                /*
                viewport.x = 0.3;//.3;//0.4;
                viewport.y = 0.3;//.3;//0.4;
                viewport.width = 0.4;//.3;//0.3;
                viewport.height = 0.4;//.3;//0.3;
                */

                // Определяем, ЧТО будем рисовать в этом Viewport'е
                // 1. Ищем камеру для этого вьюпорта
                Camera *camera = nullptr;
                if (systemState.entityManager.hasComponent<ViewportCameraTarget>(viewportEntity)) {
                    auto target = systemState.entityManager.getComponent<ViewportCameraTarget>(viewportEntity);
                    camera = &systemState.entityManager.getComponent<Camera>(target.targetEntity);
                }

                // 2. Ищем WebView для этого вьюпорта
                Texture::TextureId webViewTextureId;

                if (systemState.entityManager.hasComponent<ViewportWebViewTarget>(viewportEntity)) {
                    auto target = systemState.entityManager.getComponent<ViewportWebViewTarget>(viewportEntity);

                    auto webViewSystem = systemState.systemManager.getSystem<WebViewSystem>();
                    // Достаем реализацию через систему-посредник
                    auto *impl = webViewSystem->GetImpl(target.targetEntity, systemState.entityManagerPtr);

                    if (impl) {
                        auto screenWidth = m_window->GetWidth();
                        auto screenHeight = m_window->GetHeight();
                        auto textureWidth = viewport.width * screenWidth;
                        auto textureHeight = viewport.height * screenHeight;

                        // 1. Управляем размером (только если изменился)
                        impl->Resize(textureWidth, textureHeight);

                        // 2. Ultralight рисует во внутренний буфер (CPU)
                        impl->Render();

                        impl->SyncTexture();

                        webViewTextureId = impl->GetTextureId();
                    }
                }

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
                m_render->ExecuteViewportRender(viewport, camera, webViewTextureId);
            }

            std::cout << "zIndexStrAll = " << zIndexStrAll << std::endl;
        }

    private:
        // std::shared_ptr<iRenderer> m_renderer;
        std::shared_ptr<iRenderGraph> m_render;
        std::shared_ptr<iTextureManager> m_textureManager;
        std::shared_ptr<Window::iWindow> m_window;
    };
}
