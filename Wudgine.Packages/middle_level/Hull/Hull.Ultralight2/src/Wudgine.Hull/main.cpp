// #include "Wudgine.Hull/MyViewListener.hpp"
// #include "Wudgine.Hull/MyLoadListener.hpp"
// #include "Wudgine.Hull/WudgineHull.hpp"
// #include "Wudgine.Shell/WudgineShell.hpp"
// #include "Wudgine.Window/Window.hpp"
// #include "Wudgine.JSBridge/JSBridge.hpp"
// #include "Wudgine.JSBridge/AsyncGit.h"
// #include "Wudgine.JSBridge/TaskScheduler.h"
// #include <GLFW/glfw3.h> // <--- Добавить
//
// #include "Wudgine.Hull/DetermineStartingURL.hpp"
//
// #include <string>
// #include <sstream>
//
// #include <AppCore/Overlay.h>
// #include <AppCore/Platform.h>
//
// #include <Ultralight/CAPI.h>
// #include <AppCore/App.h>
//
// #include "../../include/Wudgine.Hull/DetermineStartingUrl.hpp"
// #include "Wudgine.Graphics/systemGroups/DrawRenderSystemGroup.hpp"
// #include "Wudgine.Graphics/systemGroups/RenderSystemGroup.hpp"
// #include "Wudgine.Graphics/systems/EndRenderSystem.hpp"
// #include "Wudgine.Graphics/systems/SpinSystem.hpp"
// #include "Wudgine.Graphics/systems/UIRenderSystem.hpp"
// #include "Wudgine.Graphics/systems/WorldToScreenSystem.hpp"
//
// // Простой HTML-код для демонстрации
// const char *kHTML =
//         "<html>"
//         "<head><style>body { background: #333; color: white; text-align: center; font-family: sans-serif; }"
//         "h1 { color: yellow; }</style></head>"
//         "<body>"
//         "<h1>Hello, Ultralight!</h1>"
//         "<p>This page is rendered by the CPU.</p>"
//         "</body>"
//         "</html>";
//
//
// //void CreateView() {
// //    ///
// //    /// Configure our View, make sure it uses the CPU renderer by
// //    /// disabling acceleration.
// //    ///
// //    ViewConfig view_config;
// //    view_config.is_accelerated = false;
// //
// //    ///
// //    /// Create an offscreen web view, 500 by 500 pixels large.
// //    ///
// //    view = renderer->CreateView(500, 500, view_config, nullptr);
// //
// //    ///
// //    /// Load raw HTML asynchronously into the view.
// //    ///
// //    view->LoadHTML("<h1>Hello World!</h1>");
// //}
//
// using namespace Wudgine::Shell;
// using namespace Wudgine::Window;
// using namespace Wudgine::Hull;
// using namespace ultralight;
//
//
// // Define our custom Logger class
// class MyLogger : public Logger {
// public:
//     MyLogger() {
//     }
//
//     virtual ~MyLogger() {
//     }
//
//     ///
//     /// Called when the library wants to print a message to the log.
//     ///
//     virtual void LogMessage(LogLevel log_level, const String &message) override {
//         // DEBUG::Info("[JSListener]: " + std::string("QWEWQE message.utf8().data() = ") + message.utf8().data());
//         // printf("%s\n", message.utf8().data());
//     }
// };
//
//
// void CallJs(const RefPtr<View> view, ultralight::String jsCode) {
//     auto res = view->EvaluateScript(jsCode);
//     // printf("%s\n CallJs res = ", res.utf8().data());
// }
//
// // Базовый случай рекурсии: когда аргументов больше нет.
// std::string formatArgs() {
//     return "";
// }
//
// // Рекурсивный шаг: обрабатывает первый аргумент и вызывает себя для остальных.
// template<typename T, typename... Args>
// std::string formatArgs(const T &first, const Args &... rest) {
//     // Вставляем кавычки вокруг строкового аргумента для JS
//     std::string result = "\"" + first + "\"";
//
//     // Если остались еще аргументы, добавляем запятую и вызываем рекурсию
//     if constexpr (sizeof...(Args) > 0) {
//         result += ", ";
//     }
//
//     return result + formatArgs(rest...);
// }
//
// // Шаблон по умолчанию для чисел и других типов
// template<typename T>
// void toJsLiteral(std::ostringstream &ss, const T &value) {
//     ss << value;
// }
//
// // Специализация для строк (добавляем кавычки)
// void toJsLiteral(std::ostringstream &ss, const std::string &value) {
//     ss << '"' << value << '"';
// }
//
// // Специализация для C-стиля строк
// void toJsLiteral(std::ostringstream &ss, const char *value) {
//     ss << '"' << value << '"';
// }
//
// // Вспомогательная функция для сбора аргументов в поток
// template<typename T, typename... Args>
// void formatArguments(std::ostringstream &ss, const T &first, const Args &... rest) {
//     toJsLiteral(ss, first);
//     if constexpr (sizeof...(rest) > 0) {
//         ss << ", ";
//         formatArguments(ss, rest...);
//     }
// }
//
// // Базовый случай для рекурсии
// void formatArguments(std::ostringstream &ss) {
//     // Ничего не делаем
// }
//
//
// template<typename... Args>
// void CallJSMethod(const RefPtr<View> view, const std::string &methodName, const Args &... args) {
//     std::ostringstream ss;
//     ss << methodName << "(";
//
//     // Этот блок кода использует правильный подход.
//     if constexpr (sizeof...(Args) > 0) {
//         formatArguments(ss, args...);
//     }
//
//     ss << ");";
//
//     std::string jsCall = ss.str();
//     ultralight::String ulString = jsCall.c_str();
//     // DEBUG::Log("jsCall = " + jsCall);
//     CallJs(view, ulString);
// }
//
// void UpdateUI(const RefPtr<View> view, double deltaTime) {
//     CallJSMethod(view, "window.Wudgine.UpdateUI", deltaTime);
// }
//
// void DrawUITexture(RefPtr<View> view, std::shared_ptr<WudgineShell> wudgineShell) {
//     // Получаем буфер после рендера, так как он уже обновлен
//     if (g_inspectorView) {
//         // view = g_inspectorView;
//         // _w(g_window->SetInputHost(static_cast<void *>(view.get())));
//     }
//     ultralight::Surface *surface = view->surface();
//
//     if (surface) {
//         ultralight::BitmapSurface *bitmap_surface =
//                 static_cast<ultralight::BitmapSurface *>(surface);
//
//         // Получаем RefPtr<Bitmap>
//         ultralight::RefPtr<ultralight::Bitmap> bitmap_ref = bitmap_surface->bitmap();
//
//         // Используем LockPixelsSafe() для доступа к данным
//         ultralight::LockedPixels<ultralight::RefPtr<ultralight::Bitmap> > locked_pixels = bitmap_ref->LockPixelsSafe();
//
//         // Проверяем, что данные существуют
//         if (locked_pixels.data()) {
//             const void *buffer = locked_pixels.data();
//             int width = bitmap_ref->width();
//             int height = bitmap_ref->height();
//
//             wudgineShell->UpdateCefTexture(buffer, width, height);
//
//         }
//     }
// }
//
// class UpdateUITemporarySystem : public iSystem<Filter<>> {
// public:
//     explicit UpdateUITemporarySystem(const std::function<void(double)> &callback) : m_callback(callback) {
//     }
//     SYSTEM_DEPENDENCIES(UpdateInGroup<Wudgine::Graphics::DrawRenderSystemGroup>, UpdateAfter<Wudgine::Graphics::WorldToScreenSystem>, UpdateBefore<Wudgine::Graphics::UIRenderSystem>)
//
//     void Update(double deltaTime) {
//         m_callback(deltaTime);
//         // UpdateUI(m_view, deltaTime);
//     }
//
// private:
//     std::function<void(double)> m_callback;
//     // RefPtr<ultralight::View> m_view;
// };
// // CONSTRUCTOR_ARGS(UpdateUITemporarySystem, RefPtr<ultralight::View>);
//
// #include <iostream>
// #include <string>
// #include <filesystem> // Для std::filesystem::path
//
// #ifdef _WIN32
// #include <windows.h>
// #elif __linux__
// #include <unistd.h>
// #elif __APPLE__
// #include <mach-o/dyld.h>
// #endif
//
// std::string get_executable_path() {
//     char buffer[1024];
// #ifdef _WIN32
//     // 윈도우즈 (Windows)
//     GetModuleFileName(NULL, buffer, sizeof(buffer));
// #elif __linux__
//     // 🐧 Linux
//     readlink("/proc/self/exe", buffer, sizeof(buffer));
// #elif __APPLE__
//     // 🍏 macOS
//     uint32_t size = sizeof(buffer);
//     if (_NSGetExecutablePath(buffer, &size) != 0) {
//         // Если буфер слишком мал, можно выделить больше памяти и попробовать снова
//         return ""; // Возвращаем ошибку для простоты
//     }
// #endif
//     return std::string(buffer);
// }
//
// namespace Wudgine::Hull {
// int WudgineHull::Run(const std::function<void()>& onRun) {
//     _w();
//     std::shared_ptr<Debug::SignalHandler> m_signalHandler;
//     m_signalHandler = std::make_shared<Debug::SignalHandler>();
//     m_signalHandler->Init();
//
//     ultralight::Settings settings;
//     // Установите путь к вашей папке с ресурсами
//     settings.file_system_path = "./assets/";
//
//     // 1. Создайте экземпляр App
//     // App::Create() предоставляет все необходимые реализации
//     // (File System, Font Loader, GPUDriver) по умолчанию.
//     // Это решит проблему "зависания".
//     // Создаем экземпляр структуры Settings
//     //    ultralight::Settings settings;
//     //    // Явно указываем имена вашей компании и приложения
//     //    settings.developer_name = "wudgine";
//     //    settings.app_name = "WudgineHull";
//     // 2. Создаем и настраиваем Config
//     ultralight::Config config;
//     // Устанавливаем путь кэша в подкаталоге вашего проекта.
//     // Это решит проблему с правами доступа.
//     std::filesystem::path executable_path = get_executable_path();
//     config.cache_path = executable_path.parent_path().parent_path().string().c_str();//"/Users/novaeiz/MyFolder/OLD/GameDev/Godot4Games/WudgineHull/";
//     std::cout << "44 123 config.cache_path = " << executable_path.parent_path().parent_path().string() << std::endl;
//     config.resource_path_prefix = "resources/";
//     config.font_hinting = ultralight::FontHinting::Smooth;
//     config.font_gamma = 3; // Добавьте эту строку
//     config.effect_quality = ultralight::EffectQuality::High;
//     config.force_repaint = true;
//     // config.max_update_time = 0.01;
//     config.scroll_timer_delay = 0.01;
//     // config.memory_cache_size = 256 * 1024 * 1024; // 256 MB
//     // config.page_cache_size = 256 * 1024 * 1024;
//     // config.max_update_time = 0;
//     // config.recycle_delay = 0;
//
//     _w();
//
//     ultralight::Platform &platform = ultralight::Platform::instance();
//     platform.set_logger(new MyLogger());
//     platform.set_config(config);
//
//     _w();
//     _w(platform.set_file_system(ultralight::GetPlatformFileSystem(config.cache_path)));
//
//     _w(platform.set_font_loader(ultralight::GetPlatformFontLoader()));
//     _w(platform.set_gpu_driver(nullptr));
//     ////    platform.set_file_system(new PlatformFilesystem("./"));
//     ////    platform.set_font_loader(new PlatformFontLoader());
//     //    // Если вы хотите рендерить на CPU, вам не нужен GPUDriver
//     //    // Но если захотите использовать GPU, вам нужно будет создать и установить его
//     ////    platform.set_gpu_driver(nullptr);
//     DEBUG::Log("123 Config set OK");
//
//     // RefPtr<ultralight::App> app = _w(ultralight::App::Create());
//
//     // В более поздних версиях Ultralight, App::Create() принимает аргументы командной строки
//     // Это передаст флаг --log-level в движок.
//
//     //    auto renderer = app->renderer();
//     // 3. Создаем Renderer напрямую.
//     DEBUG::Log("1-1 Config set OK");
//
//     auto renderer = _w(ultralight::Renderer::Create());
//     DEBUG::Log("2 Config set OK");
//
//     g_renderer = renderer;
//     DEBUG::Log("App created OK");
//     ///
//     /// Configure our View, make sure it uses the CPU renderer by
//     /// disabling acceleration.
//     ///
//     ViewConfig view_config;
//     view_config.is_transparent = true;
//     view_config.is_accelerated = false;
//     ///
//     /// Create an offscreen web view, 500 by 500 pixels large.
//     ///
//
//     ///
//     /// Load raw HTML asynchronously into the view.
//     ///
//     _w();
//     DEBUG::Log("1 OK");
//
//     // Инициализация Ultralight
//     //    _w(ultralight::Platform::instance().set_config(ultralight::Config()));
//     DEBUG::Log("1 OK");
//
//     //    auto renderer = _w(ultralight::Renderer::Create());
//     DEBUG::Log("1 OK");
//
//     // g_app = App::Create();
//
//     // g_window2 = ultralight::Window::Create(g_app->main_monitor(), 1280, 720,
//       // false, kWindowFlags_Titled | kWindowFlags_Resizable);
//
//     RefPtr<View> view;
//     // g_overlay = Overlay::Create(g_window2, 1280, 720, 0, 0);
//     // Создание View (аналог браузера)
//     // view = g_overlay->view();//_w(renderer->CreateView(1280, 720, view_config, nullptr));
//     view = _w(renderer->CreateView(1280, 720, view_config, nullptr));
//     g_view = view;
//
//
//
//     DEBUG::Log("1 OK");
//
//     //    _w(view->LoadHTML("<h1>Hello World!</h1>"));
//     // _w(view->LoadURL("file:///assets/index.html"));
//     //    _w(view->LoadURL("https://youtube.com"));
//     DEBUG::Log("1 OK");
//
//     //    // Инициализация вашего менеджера текстур
//     //    Wudgine::Render::Vulkan::VulkanTextureManager myTextureManager;
//     //    Wudgine::Render::Vulkan::TextureId myTextureId;
//     //
//     //    // 4. Создание слушателя и привязка его к View
//     //    auto myListener = new MySurfaceListener(&myTextureManager, myTextureId);
//     //    view->surface()->set_listener(myListener);
//     //
//     //    // Загрузка HTML
//     //    view->LoadHTML(kHTML);
//     //
//     //    // Основной цикл приложения
//     //    while (true) {
//     //        // Обновление и рендеринг Ultralight
//     //        renderer->Update();
//     //        renderer->Render();
//     //
//     //        // Проверка на обновления
//     //        if (view->is_dirty()) {
//     //            std::cout << "View is dirty, forcing an update." << std::endl;
//     //        }
//     //
//     //        // Для примера, можно выйти через несколько итераций
//     //        // В реальном приложении здесь будет цикл обработки событий
//     //        // if (exit_condition) break;
//     //    }
//     DEBUG::Log("2-1 OK");
//
//
//     std::shared_ptr<WudgineHull> wudgineHull = std::make_shared<WudgineHull>();
//     DEBUG::Log("2-2 OK");
//
//     std::shared_ptr<WudgineShell> wudgineShell = WudgineShell::Create(wudgineHull);
//     std::shared_ptr<Wudgine::Window::Window> window;
//
//     DEBUG::Log("2 OK");
//
//
//     // --- Получаем нативный хэндл из приложения ---
//     void *nativeHandle = wudgineShell->InitializeAndGetNativeHandle(
//         [&window](size_t width, size_t height, std::string title) {
//             window = std::make_shared<Wudgine::Window::Window>(width, height, title.c_str());
//
//             // g_window3 = std::make_shared<UltralightWindow>(g_window2);
//             // return std::static_pointer_cast<Wudgine::Window::iWindow>(g_window3);
//             return window;
//         });
//
//     DEBUG::Log("3 OK");
//
//     wudgineShell->Init();
//     DEBUG::Log("3-1 OK");
//
//     _w(window->SetInputHost(static_cast<void *>(view.get())));
//     g_window = window;
//     DEBUG::Log("3-2 OK");
//
//
//     auto wudgineRuntime = _w(wudgineShell->getWudgineRuntime());
//     auto engine = _w(wudgineRuntime->getEngine());
//     auto worldManager = _w(engine->getWorldManager());
//     auto world = _w(worldManager->getWorld(WorldId(1)));
//     auto entityManager = _w(world->getEntityManager());
//     auto systemManager = _w(world->getSystemManager());
//
//
//     _w(view->set_view_listener(new MyViewListener()));
//     DEBUG::Log("4 OK");
//
//     DEBUG::Log("5 OK");
//
//     auto jsBridge = std::make_shared<Wudgine::JSBridge::JSBridge>(wudgineShell);
//     jsBridge->SetEntityManager(entityManager);
//     DEBUG::Log("6 OK");
//     _w(view->set_load_listener(new MyLoadListener(jsBridge)));
//
//     //_w(view->LoadURL("https://docus.dev/en"));
//
//     // auto localUrl = "file://" + executable_path.parent_path().parent_path().string() + "/resources/frontend/public/index.html";
//     // auto isUrlDevMode = false;
//     // auto devModeUrl = "http://localhost:3000";
//     // // if (isUrlDevMode) {
//     // //     loadUrl = devModeUrl;
//     // // } else {
//     // localUrl = "file:///resources/frontend/public/index.html";
//
//     auto loadUrl = DetermineStartingURL();
//
//     // }
//     // String loadUrl = (localUrl).c_str();
//     DEBUG::Log("7 OK loadUrl = " + loadUrl);
//
//     _w(view->LoadURL(DetermineStartingURL().c_str()));
//     // _w(view->LoadURL("/Users/novaeiz/Wudafk/GameDev/Wudgine/Wudgine.Examples.EmptyProject10/test.html"));
//     // _w(view->LoadURL("https://google.com"));
//
//
//     //===
//
//     // view->CreateLocalInspectorView();
//     // inspector_view->Resize(500, 500);
//     //===
//
//     // auto updateUITemporarySystem = std::make_shared<UpdateUITemporarySystem>([view](double deltaTime) {
//     //     UpdateUI(view, deltaTime);
//     // });
//
//     /*
//
//     Core2D
//     Core3D
//     Ultralight(UI)
//     Render
//
//      */
//
//     bool qwe = false;
//
//     systemManager->RegisterSystem<UpdateUITemporarySystem>([&qwe, renderer, view, wudgineShell](double deltaTime) {
//         // DEBUG::Info("UpdateUITemporarySystem::Update deltaTime = " + std::to_string(deltaTime));
//         // if (!qwe) {
//             // qwe = true;
//             // deltaTime = 10000;
//         // }
//         UpdateUI(view, deltaTime);
//         renderer->Update();
//         renderer->Render();
//         DrawUITexture(view, wudgineShell);
//     });
//
//     // systemManager->AddSystem<UpdateUITemporarySystem>(updateUITemporarySystem);
//     // systemManager->SetupGroups();
//
//     DEBUG::Log("7 OK");
//
//     wudgineShell->Run(onRun, [renderer, view, wudgineShell](double deltaTime) {
//     // DEBUG::Log("8 OK");
//
//         //DEBUG::Log("wudgineShell->isAppReady = " + std::to_string(wudgineShell->isAppReady));
//         // if (wudgineShell->isAppReady) {
//         // view->EvaluateScript("window.Wudgine.UpdateUI(16)");
//         // }
//
//         // window.wudgine.Runtime.getGameLoopSystem().Tick();
//
//         API::TaskScheduler::GetInstance().RunTasks();
//     });
//
//     renderer.reset();
//     wudgineShell.reset();
//     wudgineHull.reset();
//
//     glfwTerminate();
//     return 0;
// }
// }
// // int main() {
// //     return RunHull();
// // }