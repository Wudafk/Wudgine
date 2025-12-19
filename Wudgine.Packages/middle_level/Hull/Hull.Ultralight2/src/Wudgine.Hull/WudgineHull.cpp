#include "Wudgine.Hull/WudgineHull.hpp"
#include "Wudgine.UI/WebViewImpl.hpp"
#include "Wudgine.UI/Utils/PathHelper.hpp"
#include "Wudgine.Shell/WudgineShell.hpp"
#include "Wudgine.Window/Window.hpp"
#include <GLFW/glfw3.h>
#include <Wudgine.JSBridge/JSBridge.hpp>

#include "Wudgine.JSBridge/TaskScheduler.h"
#include "Wudgine.Graphics/systems/WebViewSystem.hpp"

namespace Wudgine::Hull {

    // class WebViewSystem : public iSystem<Filter<>> {
    // public:
    //     // Конструктор принимает лямбду, которую мы передаем в RegisterSystem
    //     explicit WebViewSystem(std::function<void(double)> callback)
    //         : m_callback(std::move(callback)) {}
    //
    //     // Макросы зависимостей (взяты из вашего оригинального UpdateUITemporarySystem)
    //     // Это гарантирует, что UI рисуется в правильный момент кадра (после мира, но до наложения UI)
    //     SYSTEM_DEPENDENCIES(
    //         UpdateInGroup<Wudgine::Graphics::DrawRenderSystemGroup>,
    //         UpdateAfter<Wudgine::Graphics::WorldToScreenSystem>
    //         // UpdateBefore<Wudgine::Graphics::UIRenderSystem>
    //     )
    //
    //     void Update(double deltaTime) {
    //         if (m_callback) {
    //             m_callback(deltaTime);
    //         }
    //     }
    //
    // private:
    //     std::function<void(double)> m_callback;
    // };

int WudgineHull::Run(const std::function<void()>& onRun) {
    // 1. Core Systems Init
    auto wudgineHull = std::make_shared<WudgineHull>();
    auto wudgineShell = Wudgine::Shell::WudgineShell::Create(wudgineHull);

    // 2. Setup Window & Native Handles
    std::shared_ptr<Wudgine::Window::Window> window;

    std::cout << "1 WudgineHull::Run: " << 1 << std::endl;

    void* nativeHandle = wudgineShell->InitializeAndGetNativeHandle(
        [&](size_t width, size_t height, std::string title) {
            window = std::make_shared<Wudgine::Window::Window>(width, height, title.c_str());
            return window;
        }
    );
    std::cout << "2 WudgineHull::Run: " << 1 << std::endl;

    uint32_t startWidth = 1280;//2500;//static_cast<uint32_t>(window->GetWidth());
    uint32_t startHeight = 720;//1200;//static_cast<uint32_t>(window->GetHeight());

    // 3. Initialize WebView Wrapper
    // We create it with default resolution, it will be resized later
    // auto webView = std::make_shared<Wudgine::UI::WebViewImpl>("");
    std::cout << "3 WudgineHull::Run: " << 1 << std::endl;

    std::cout << "4 WudgineHull::Run: " << 1 << std::endl;

    wudgineShell->Init();

    std::cout << "5 WudgineHull::Run: " << 1 << std::endl;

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

    // We register a lambda system that drives the WebView
    // auto webViewSystem_ = systemManager->RegisterSystem<WebViewSystem>([](double deltaTime) {
    // });

    // // We register a lambda system that drives the WebView
    // auto webViewSystem_ = systemManager->RegisterSystem<WebViewSystem>([webView](double deltaTime) {
    //     return;
    //     if (!webView) return; // Защита от пустого указателя
    //     webView->Update(deltaTime);  // Update JS
    //     webView->Render();           // Ultralight Render
    //     webView->SyncTexture();      // Copy pixels to GPU
    // });

    std::cout << "6-1 WudgineHull::Run: " << 1 << std::endl;

    // 9. Run Loop
    wudgineShell->Run([onRun, world, systemManager]() {


        // We register a lambda system that drives the WebView
        auto webViewSystem = systemManager->RegisterSystem<Graphics::WebViewSystem>();
        std::cout << "7 WudgineHull::Run: " << 1 << std::endl;

        // 7. Load Initial URL
        std::string startUrl = Utils::PathHelper::DetermineStartUrl();
        std::cout << "StartUrl: " << startUrl << std::endl;

        auto mainWebViewEntity = world->entityManager->createEntity();
        world->entityManager->addComponent<Graphics::WebView>(mainWebViewEntity, startUrl);

        auto webViewImpl = webViewSystem->GetImpl(mainWebViewEntity, world->entityManager);

        // webView->Initialize(world->getEntityManager());

        // auto jsBridge = std::make_shared<Wudgine::JSBridge::JSBridge>(wudgineShell);
        // Wu::DI::DIContainer::GetShared()->Register(jsBridge);
        // jsBridge->SetEntityManager(world->getEntityManager());
        //
        // // Dependency Injection: Give Bridge to WebView
        // webView->SetJSBridge(jsBridge);


        // auto jsBridge = webView->GetJSBridge();
        // std::cout << "Hull Last CHECK!!: (2-3)" << std::endl;
        //
        // jsBridge->SetEntityManager(world->getEntityManager());


        // 6. Connect Texture Sync
        // When WebView renders, it calls this lambda to update the Wudgine texture
        // webView->SetTextureUpdateCallback(
        //     [wudgineShell](const void* buffer, int width, int height) {
        //         return;
        //         wudgineShell->UpdateCefTexture(buffer, width, height);
        //     }
        // );

        // webView->LoadUrl(startUrl);

        onRun();

    }, [](double deltaTime) {
        API::TaskScheduler::GetInstance().RunTasks();
    });

    // Cleanup
    glfwTerminate();
    return 0;
}

WudgineHull::WudgineHull() {}

}
