#include "Wudgine.Hull/WudgineHull.hpp"
#include "Wudgine.UI/WebViewImpl.hpp"
#include "Wudgine.UI/Utils/PathHelper.hpp"
#include "Wudgine.Shell/WudgineShell.hpp"
#include "Wudgine.Window/Window.hpp"
#include <GLFW/glfw3.h>
#include <Wudgine.Graphics/components/Viewport.hpp>
#include <Wudgine.Graphics/components/ViewportCameraTarget.hpp>
#include <Wudgine.Graphics/components/ViewportWebViewTarget.hpp>
#include <Wudgine.JSBridge/JSBridge.hpp>

#include "Wudgine.JSBridge/TaskScheduler.h"
#include "Wudgine.Graphics/systems/WebViewSystem.hpp"
#include "Wudgine.Graphics/systems/ViewportRegistrationSystem.hpp"

namespace Wudgine::Hull {
    int WudgineHull::Run(const std::function<void(Entity)> &onRun) {
        // 1. Core Systems Init
        auto wudgineHull = std::make_shared<WudgineHull>();
        auto wudgineShell = Wudgine::Shell::WudgineShell::Create(wudgineHull);

        // 2. Setup Window & Native Handles
        std::shared_ptr<Wudgine::Window::Window> window;

        std::cout << "1 WudgineHull::Run: " << 1 << std::endl;

        void *nativeHandle = wudgineShell->InitializeAndGetNativeHandle(
            [&](size_t width, size_t height, std::string title) {
                window = std::make_shared<Wudgine::Window::Window>(width, height, title.c_str());
                return window;
            }
        );

        wudgineShell->Init();

        std::cout << "5 WudgineHull::Run: " << 1 << std::endl;

        //TODO: вернуть инпуты
        // 4. Connect Inputs
        // Passing the View pointer as the InputHost allows Ultralight to process mouse/keyboard
        // if (window && webView->GetUnderlyingView()) {
        //     window->SetInputHost(static_cast<void*>(webView->GetUnderlyingView().get()));
        // }

        // 5. Connect JS Bridge
        auto wudgineRuntime = wudgineShell->getWudgineRuntime();

        auto engine = wudgineRuntime->getEngine();
        auto world = engine->getWorldManager()->getWorld(WorldId(1));

        // 8. Register ECS System for UI Updates
        auto systemManager = world->getSystemManager();
        std::cout << "6 WudgineHull::Run: " << 1 << std::endl;

        std::cout << "6-1 WudgineHull::Run: " << 1 << std::endl;

        auto entityManager = world->entityManager;

        // 9. Run Loop
        wudgineShell->Run([onRun, world, systemManager, entityManager]() {
                              // We register a lambda system that drives the WebView

                              systemManager->RegisterSystem<Graphics::ViewportRegistrationSystem>();
                              auto webViewSystem = systemManager->RegisterSystem<Graphics::WebViewSystem>();
                              std::cout << "7 WudgineHull::Run: " << 1 << std::endl;

                              // 7. Load Initial URL
                              std::string startUrl = Utils::PathHelper::DetermineStartUrl();
                                startUrl = "http://localhost:3000";
                              std::cout << "StartUrl: " << startUrl << std::endl;


                              auto cameraEntity = entityManager->createEntity();
                              Camera camera = entityManager->addComponent<ECS::Camera>(cameraEntity, 45, 0.1f, 100.0f);

                              Entity appViewportEntity = entityManager->createEntity();
                              auto &viewport2 = entityManager->addComponent<Wudgine::Graphics::Viewport>(
                                  appViewportEntity, 0, 0, 1, 1);
                              viewport2.zIndex = 0;

                              auto mainWebViewEntity = entityManager->createEntity();
                                entityManager->addComponent<Graphics::WebView>(mainWebViewEntity, startUrl);
                              // entityManager->addComponent<Graphics::WebView>(mainWebViewEntity, "https://google.com");//startUrl);

                              entityManager->addComponent<Wudgine::Graphics::ViewportCameraTarget>(
                                  appViewportEntity, cameraEntity);
                              entityManager->addComponent<Wudgine::Graphics::ViewportWebViewTarget>(
                                  appViewportEntity, mainWebViewEntity);


                              onRun(mainWebViewEntity);
                          }, [](double deltaTime) {
                              API::TaskScheduler::GetInstance().RunTasks();
                          });

        // Cleanup
        glfwTerminate();
        return 0;
    }

    WudgineHull::WudgineHull() {
    }
}
