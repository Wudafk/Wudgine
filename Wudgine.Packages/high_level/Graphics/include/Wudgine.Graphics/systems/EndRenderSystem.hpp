#pragma once

#include "ECS/System/iSystem.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Render/Renderable.hpp" // Включаем нашу новую структуру
#include <vector>
#include <ECS/Entity/EntityManager.hpp>
#include <ECS/System/SystemState.hpp>
#include <Wudgine.Render/iTextureManager.hpp>
#include <Wudgine.Window/iWindow.hpp>

#include "WebViewSystem.hpp"
#include "Wudgine.Graphics/systemGroups/EndRenderSystemGroup.hpp"
#include "Wudgine.Graphics/components/Viewport.hpp"
#include "Wudgine.Graphics/components/WebView.hpp"
#include "Wudgine.Graphics/components/ViewportCameraTarget.hpp"
#include "Wudgine.Graphics/components/ViewportWebViewTarget.hpp"

namespace Wudgine::Graphics {
    using namespace Wudgine::Render;
    using namespace Wudgine::RenderGraph;

    class EndRenderSystem : public iSystem<Sorting<UpdateInGroup<EndRenderSystemGroup>>,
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
            // std::shared_ptr<iRenderer> p_renderer,
            std::shared_ptr<iRenderGraph> p_render
            ,
            std::shared_ptr<iTextureManager> p_textureManager,
    std::shared_ptr<Wudgine::Window::iWindow> p_window
            )
            :
            // m_renderer(std::move(p_renderer)),
            m_render(std::move(p_render))
        , m_textureManager(std::move(p_textureManager))
        , m_window(std::move(p_window))
        {
        }

        // CONSTRUCTOR_ARGS_NEW(Wudgine::Graphics::EndRenderSystem, Wudgine::Render::iRenderer, Wudgine::RenderGraph::iRenderGraph);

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
            for(auto viewportEntity : view) {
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
                Camera* camera = nullptr;
                if (systemState.entityManager.hasComponent<ViewportCameraTarget>(viewportEntity)) {
                    auto target = systemState.entityManager.getComponent<ViewportCameraTarget>(viewportEntity);
                    camera = &systemState.entityManager.getComponent<Camera>(target.targetEntity);
                }

                // 2. Ищем WebView для этого вьюпорта
                WebView* webViewData = nullptr;
                Texture::TextureId webViewTextureId;

                if (systemState.entityManager.hasComponent<ViewportWebViewTarget>(viewportEntity)) {
                    auto target = systemState.entityManager.getComponent<ViewportWebViewTarget>(viewportEntity);
                    webViewData = &systemState.entityManager.getComponent<WebView>(target.targetEntity);

                    auto webViewSystem = systemState.systemManager.getSystem<WebViewSystem>();
                    // Достаем реализацию через систему-посредник
                    auto* impl = webViewSystem->GetImpl(target.targetEntity, systemState.entityManagerPtr);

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

        //
        //                 // 3. Работа с текстурой Вулкана
        //                 if (webViewData->textureId.GetGUID().isEmpty()) {
        //                     std::cout << "CREATING NEW TEXTURE" << std::endl;
        //                     // Создаем текстуру в менеджере один раз
        //                     std::cout << "check screenWidth = " << screenWidth << std::endl;
        //                     std::cout << "check screenHeight = " << screenHeight << std::endl;
        //                     std::cout << "check textureWidth = " << textureWidth << std::endl;
        //                     std::cout << "check textureHeight = " << textureHeight << std::endl;
        //                     auto newId = m_textureManager->CreateRuntimeTexture(textureWidth, textureHeight);
        //                     webViewData->textureId = newId;
        //                 }
        //
        // auto testTextureId = Wudgine::Asset::Texture::TextureId(AssetGUID::FromPath("/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/modules/Wudgine/demo/meshes/Cube/Cube_BaseColor2.png"));
        //
        //
        //                 auto pixels = impl->GetPixels();
        //                 if (pixels) {
        //                     // 4. Синхронизация: Заливаем пиксели из Impl (CPU) в TextureId (GPU)
        //
        //                     m_textureManager->UpdateTextureBuffer(
        //                         testTextureId,//webViewData->textureId,
        //                         pixels,
        //                         textureWidth,
        //                         textureHeight
        //                     );
        //
        //                     impl->UnlockPixels(); // КРИТИЧЕСКИ ВАЖНО: Разблокируем сразу после копирования
        //                 }
                         webViewTextureId = impl->GetTextureId();//testTextureId;//webViewData->textureId;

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
                m_render->ExecuteViewportRender(viewport, camera, webViewTextureId);

                // glm::vec4 viewRect = {viewport.x, viewport.y, viewport.width, viewport.height};
                // m_render->RenderFrame(*camera, viewport);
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
