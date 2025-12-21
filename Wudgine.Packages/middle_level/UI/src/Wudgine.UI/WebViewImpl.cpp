#include "Wudgine.UI/WebViewImpl.hpp"
#include <Ultralight/Ultralight.h>
#include <AppCore/Platform.h>
#include "Wudgine.JSBridge/JSBridge.hpp"
#include <iostream>
#include <sstream>
#include <filesystem>
#include <utility>

#include "Wudgine.Render/UIRenderable.hpp"
#include "Utils/PathHelper.hpp"

namespace Wudgine::UI {

    // --- Внутренние классы-слушатели ---

    class WebViewLogger : public ultralight::Logger {
    public:
        void LogMessage(ultralight::LogLevel log_level, const ultralight::String& message) override {
            if(log_level == ultralight::LogLevel::Error)
                 std::cerr << "[UL Error]: " << message.utf8().data() << std::endl;
            else
                 std::cout << "[UL Info]: " << message.utf8().data() << std::endl;
        }
    };

    class WebViewLoadListener : public ultralight::LoadListener {
        std::weak_ptr<Wudgine::JSBridge::JSBridge> m_bridge;
    public:
        explicit WebViewLoadListener(std::shared_ptr<Wudgine::JSBridge::JSBridge> bridge) : m_bridge(bridge) {}

        void OnWindowObjectReady(ultralight::View* caller, uint64_t frame_id, bool is_main_frame, const ultralight::String& url) override {
            if (auto bridge = m_bridge.lock()) {
                bridge->SetupView(caller);
            }
        }
    };

    class WebViewViewListener : public ultralight::ViewListener {
    public:
        void OnAddConsoleMessage(ultralight::View* caller, const ultralight::ConsoleMessage& message) override {
             std::cout << "[JS Console]: " << message.message().utf8().data() << std::endl;
        }
    };

    // --- Реализация WebView ---

    WebViewImpl::WebViewImpl(std::string url) : m_url(std::move(url)) {}

    WebViewImpl::~WebViewImpl() {
        m_view = nullptr;
        m_renderer = nullptr;
    }

    void WebViewImpl::Initialize(std::shared_ptr<Wudgine::Window::iWindow> window, std::shared_ptr<ECS::EntityManager> entityManager, std::shared_ptr<Render::iTextureManager> textureManager, std::shared_ptr<Render::iMaterialManager> materialManager) {
        if (m_initialized) return;

        m_window = window;
        m_textureManager = textureManager;
        m_materialManager = materialManager;

        auto startWidth = 1280;
        auto startHeight = 720;

        std::string texturePath = "dynamic://webview_" + std::to_string(reinterpret_cast<uintptr_t>(this));
        m_webViewTextureId = m_textureManager->CreateRuntimeTexture(startWidth, startHeight, texturePath);
        auto materialAsset = m_materialManager->CreateMaterialForTexture(m_webViewTextureId);;
        m_webViewMaterialId = materialAsset->id;
        auto uiEntity = entityManager->createEntity();

        std::cout << "WebViewImpl Init -> m_webViewTextureId.GetGUID() = " << m_webViewTextureId.GetGUID() << std::endl;

        entityManager->addComponent<Render::UIRenderable>(uiEntity,
                                                          m_webViewMaterialId,
                                                          Math::vec2(0.5f, 0.5f),
                                                          Math::vec2(1.0f, 1.0f),
                                                          Math::vec4(1.0f, 1.0f, 1.0f, 0.5f),
                                                          0.9f
        );


        auto jsBridge = std::make_shared<Wudgine::JSBridge::JSBridge>();
        jsBridge->SetEntityManager(std::move(entityManager));
        m_jsBridge = jsBridge;

        SetupConfig();

        m_renderer = ultralight::Renderer::Create();
        CreateView(startWidth, startHeight);

        m_initialized = true;
    }

    void WebViewImpl::SetupConfig() {
        ultralight::Config config;

        // Cache path relative to executable
        std::filesystem::path exePath = Wudgine::Utils::PathHelper::GetExecutablePath();
        config.cache_path = ultralight::String(exePath.parent_path().parent_path().string().c_str());
        std::cout << "config.cache_path = " << config.cache_path.utf8().data() << std::endl;
        config.resource_path_prefix = "resources/";
        config.font_hinting = ultralight::FontHinting::Smooth;
        config.font_gamma = 2.2;
        config.force_repaint = true; // Useful for game loops

        ultralight::Platform& platform = ultralight::Platform::instance();

        m_logger = std::make_unique<WebViewLogger>();
        platform.set_logger(m_logger.get());
        platform.set_config(config);
        platform.set_font_loader(ultralight::GetPlatformFontLoader());
        platform.set_file_system(ultralight::GetPlatformFileSystem(config.cache_path));

        // CPU Rendering (No GPU Driver set)
        platform.set_gpu_driver(nullptr);
    }

    void WebViewImpl::CreateView(uint32_t width, uint32_t height) {
        ultralight::ViewConfig viewConfig;
        viewConfig.is_transparent = true;
        viewConfig.is_accelerated = false;

        m_view = m_renderer->CreateView(width, height, viewConfig, nullptr);

        m_viewListener = std::make_unique<WebViewViewListener>();
        m_view->set_view_listener(m_viewListener.get());

        m_loadListener = std::make_unique<WebViewLoadListener>(m_jsBridge);
        m_view->set_load_listener(m_loadListener.get());

        double scale = m_window->getSystemDisplayScale();
        m_view->set_device_scale(scale); // Устанавливаем масштаб

        m_jsBridge->SetupView(m_view);

        if (!m_url.empty()) m_view->LoadURL(m_url.c_str());
    }

    void WebViewImpl::Update(double deltaTime) {
        if (!m_view) return;

        // Интеграция с JS Update циклом
        std::ostringstream ss;
        ss << "if(window.Wudgine && window.Wudgine.UpdateUI) window.Wudgine.UpdateUI(" << deltaTime << ");";
        m_view->EvaluateScript(ss.str().c_str());
    }

    void WebViewImpl::Render() {
        if (m_renderer) {
            m_renderer->Update();
            m_renderer->Render();
        }
    }

    void WebViewImpl::Resize(uint32_t width, uint32_t height) {
        if (width < 1) width = 1;
        if (height < 1) height = 1;

        if (m_width != width || m_height != height) {
            m_width = width;
            m_height = height;
            if (m_view) m_view->Resize(width, height);
        }
    }

    void WebViewImpl::SyncTexture() {
        // return;//TODO:: Это работало для рисования текстуры из ultralight
        // if (!m_view || !m_textureCallback) return;
        // std::cout << "0 SyncTexture" << std::endl;

        if (!m_view) return;

        // std::cout << "1 SyncTexture" << std::endl;

        ultralight::Surface* surface = m_view->surface();
        if (!surface) return;
        // std::cout << "2 SyncTexture" << std::endl;

        auto bitmapSurface = static_cast<ultralight::BitmapSurface*>(surface);
        auto bitmap = bitmapSurface->bitmap();

        auto lockedPixels = bitmap->LockPixelsSafe();
        auto* pixels = lockedPixels.data();
        if (pixels) {
            // Обновляем GPU-буфер нашей собственной текстуры
            m_textureManager->UpdateTextureBuffer(
                m_webViewTextureId,
                pixels,
                m_width,
                m_height
            );
            UnlockPixels();

            // m_textureCallback(lockedPixels.data(), bitmap->width(), bitmap->height());
        }
    }

    void WebViewImpl::LoadUrl(const std::string& url) {
        m_url = url;
        if (m_view) m_view->LoadURL(m_url.c_str());
    }

    const void* WebViewImpl::GetPixels() const {
        // auto surface = m_view->surface();
        // if (surface->is_bitmap()) {
        //     // const ultralight::BitmapSurface* bitmap_surface =
        //     //     static_cast<const ultralight::BitmapSurface*>(surface);
        //     //
        //     // // 2. Получаем доступ к пиксельному буферу
        //     // const ultralight::Bitmap& bitmap = bitmap_surface->bitmap();
        //     // const void* buffer = bitmap.data();
        //     // int width = bitmap.width();
        //     // int height = bitmap.height();
        //     //
        //     //
        //     // // 3. Передаем буфер в вашу функцию Vulkan
        //     // m_wudgineShell->UpdateCefTexture(buffer, width, height);
        //     //
        //     // //            if (m_textureManager) {
        //     // //                m_textureManager->UpdateTextureBuffer(m_textureId, buffer, width, height);
        //     // //            }
        // }
        // // if (!m_view) return nullptr;
        // // auto surface = m_view->surface();
        // // if (!surface) return nullptr;
        // //
        // // auto bitmapSurface = static_cast<ultralight::BitmapSurface*>(surface);
        // // return bitmapSurface->bitmap()->LockPixels(); // Не забыть сделать Unlock потом или использовать LockPixelsSafe

        return nullptr;
    }

    void WebViewImpl::UnlockPixels() const {
        if (m_view && m_view->surface()) {
            auto bitmapSurface = static_cast<ultralight::BitmapSurface*>(m_view->surface());
            bitmapSurface->bitmap()->UnlockPixels();
        }
    }

    const std::shared_ptr<Wudgine::JSBridge::JSBridge> WebViewImpl::GetJSBridge() const {
        return m_jsBridge;
    }


}
