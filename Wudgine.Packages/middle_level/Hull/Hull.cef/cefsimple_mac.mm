
#ifdef DEBUG
#undef DEBUG
#endif
#import <Cocoa/Cocoa.h>
#include <functional>
#include <unistd.h>
#include "include/cef_app.h"
#include "include/cef_command_line.h"
#include "include/wrapper/cef_helpers.h"
#include "include/cef_sandbox_mac.h"
#include "simple_app.h"
#include "simple_handler.h"
//#include "src/PlatformWindow/PlatformWindow.h"
#import "include/wrapper/cef_library_loader.h"
//#import "src/VulkanAPI/VulkanRenderer.h"

//#include "Wudgine.Shell/WudgineShell.hpp"
//#include "Wudgine.Shell/WudgineShellContext.hpp"
#include "src/Wudgine.Shell.Window/include/Window.hpp"

// NSAutoreleasePool заменен на блок @autoreleasepool,
// который является современным и ARC-совместимым способом
// управления памятью в Objective-C.

@interface AppDelegate : NSObject <NSApplicationDelegate>
@end

@implementation AppDelegate
- (void)applicationWillTerminate:(NSNotification *)notification {
    CefQuitMessageLoop();
}
@end

class WudgineHull : public Wudgine::Shell::WudgineShellContext {
public:
    void RenderProcessUpdate() override {
        CefDoMessageLoopWork();
    }
};


int main(int argc, char *argv[]) {
    std::shared_ptr<WudgineHull> wudgineHull = std::make_shared<WudgineHull>();

    std::cout << ::getpid() << "::" << ::getppid() << ": [SubProcess]  "
              << __FILE__ << ": " << __PRETTY_FUNCTION__ << std::endl;

    for (int i = 0; i < argc; ++i) {
        std::cout << "[SubProcess] arg " << i << ": " << argv[i] << std::endl;
    }
    std::cout << "1 lol" << std::endl;

#ifdef __APPLE__
    // Load the CEF framework library at runtime instead of linking directly
    // as required by the macOS sandbox implementation.
    CefScopedLibraryLoader library_loader;
    if (!library_loader.LoadInMain())
        return 1;
#endif

    @autoreleasepool {
        CefScopedSandboxContext sandbox_context;
        CefMainArgs main_args(argc, argv);

        // Инициализация NSApplication
        NSApplication *nsApp = [NSApplication sharedApplication];
        AppDelegate *delegate = [[AppDelegate alloc] init];
        [nsApp setDelegate:delegate];
        [nsApp setActivationPolicy:NSApplicationActivationPolicyRegular];

        // Инициализация CEF-приложения для обработки аргументов командной строки.
        CefRefPtr<CefApp> app(new SimpleApp());

        // Шаг 1: Вызов CefExecuteProcess. Это обязательный шаг!
        // Передаем app и sandbox_context
        int exit_code = CefExecuteProcess(main_args, app, nullptr);
        if (exit_code >= 0) {
            // Дочерний процесс уже завершил свою работу.
            return exit_code;
        }

        // Если это главный процесс, мы продолжаем инициализацию.
        CefSettings settings;
        CefString(&settings.log_file) = "/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/src/Hull/debug.log";
        settings.log_severity = LOGSEVERITY_INFO;

        settings.windowless_rendering_enabled = true;
        settings.external_message_pump = true; // Важно: используем собственный цикл
        settings.multi_threaded_message_loop = false; // Важно: используем собственный цикл

        settings.background_color = CefColorSetARGB(0, 0, 0, 0); // Прозрачный фон

        if (!CefInitialize(main_args, settings, app, nullptr)) {
            std::cerr << "CEF initialization failed." << std::endl;
            return CefGetExitCode();
        }

        // --- ИНИЦИАЛИЗАЦИЯ VULKAN и ОКНА ---
        // Создание окна
        std::shared_ptr<WudgineShell> wudgineShell = std::make_shared<WudgineShell>(wudgineHull);
////#ifdef WUDGINE_EDITOR_BUILD
////        application = std::make_unique<EditorApp>();
////#else
////        application = std::make_unique<RuntimeApp>();
////#endif

        std::shared_ptr<Wudgine::Shell::Window::Window> window;

        // --- Получаем нативный хэндл из приложения ---
        void *nativeHandle = wudgineShell->InitializeAndGetNativeHandle(
                [&window](size_t width, size_t height, std::string title) {
                    // Теперь компилятор знает, что у лямбда-функции есть параметры,
                    // и она возвращает std::unique_ptr<Wudgine::Shell::Window::iWindow>
                    window = std::make_shared<Wudgine::Shell::Window::Window>(width, height, title.c_str());
                    return window;
                });
//        // Инициализация Vulkan
////        VulkanRenderer vulkan_renderer;
////        if (!vulkan_renderer.Initialize(1280, 720, nativeHandle)) {
////            return -1;
////        }
//
//        std::cout << "0-2 lol" << std::endl;
        //====

        // --- СОЗДАНИЕ БРАУЗЕРА ДЛЯ OSR ---
        // Эти строки должны быть в main-потоке, после инициализации CEF.
        CefWindowInfo window_info;
        window_info.SetAsWindowless(reinterpret_cast<CefWindowHandle>(nativeHandle));

        CefBrowserSettings browser_settings;
        browser_settings.windowless_frame_rate = 60;

        // Создаем хэндлер для OSR
        CefRefPtr<SimpleHandler> handler(new SimpleHandler(
                wudgineShell,
                false, true));
        std::string url = "file:///Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/src/Hull/html/index.html";//"https://www.youtube.com";
//        std::string url = "file:///Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/src/Hull/html/index.html";//"https://www.google.com";
//        CefRegisterSchemeHandlerFactory("local", "", new MySchemeHandlerFactory());
//        browser->GetMainFrame()->LoadURL("local://index.html");
//
//        // Создаем браузер
        auto browser = CefBrowserHost::CreateBrowserSync(window_info, handler, url, browser_settings, nullptr, nullptr);
//        // Запускаем выбранный режим
        window->SetInputHost(browser->GetVoidPtr());

        wudgineShell->Run(
//                std::move(wudgineShell)
//                browser
        );
//
//        // Завершение
        browser.release();

        wudgineShell.reset();
        wudgineHull.reset();
        CefShutdown();
    } // Конец блока @autoreleasepool

    return 0;
}