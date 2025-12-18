#include "Wudgine.UI/WebView.hpp"
#include "Wudgine.UI/Utils/PathHelper.hpp"
#include <AppCore/Platform.h>
#include <Ultralight/Platform.h>
#include <sstream>

namespace Wudgine::Hull {

    // --- Internal Listeners Implementation ---
    
    class WebViewLogger : public ultralight::Logger {
    public:
        void LogMessage(ultralight::LogLevel log_level, const ultralight::String& message) override {
            // Integrate with your engine's logging system here
            // DEBUG::Info("[Ultralight]: " + std::string(message.utf8().data()));
            if(log_level == ultralight::LogLevel::Error)
                 std::cerr << "[UL Error]: " << message.utf8().data() << std::endl;
        }
    };

    class WebViewLoadListener : public ultralight::LoadListener {
        std::weak_ptr<Wudgine::JSBridge::JSBridge> m_bridge;
    public:
        explicit WebViewLoadListener(std::shared_ptr<Wudgine::JSBridge::JSBridge> bridge) 
            : m_bridge(bridge) {}

        void SetBridge(std::shared_ptr<Wudgine::JSBridge::JSBridge> bridge) { m_bridge = bridge; }

        void OnWindowObjectReady(ultralight::View* caller, uint64_t frame_id, bool is_main_frame, const ultralight::String& url) override {
            if (auto bridge = m_bridge.lock()) {
                bridge->SetupView(caller);
            }
        }
    };

    class WebViewViewListener : public ultralight::ViewListener {
        WebView* m_owner;
    public:
        explicit WebViewViewListener(WebView* owner) : m_owner(owner) {}

        void OnAddConsoleMessage(ultralight::View* caller, const ultralight::ConsoleMessage& message) override {
             // Forward JS console logs to C++ stdout/logger
             std::cout << "[JS Console]: " << message.message().utf8().data() << std::endl;
        }

        ultralight::RefPtr<ultralight::View> OnCreateInspectorView(ultralight::View* caller, bool is_local, const ultralight::String& inspected_url) override {
            // Logic to spawn a separate Inspector view
            // In a real engine, this might create a new Window, but here we just create the view.
            return nullptr; // Simplified for now, or use the logic from original code if needed
        }
    };

    // --- WebView Class Implementation ---

    WebView::WebView(uint32_t width, uint32_t height) 
        : m_width(width), m_height(height) {
    }

    WebView::~WebView() {
        // Ensure renderer is destroyed after views
        m_view = nullptr;
        m_renderer = nullptr;
    }

    void WebView::Initialize() {
        if (m_initialized) return;

        SetupConfig();

        // Create Renderer
        m_renderer = ultralight::Renderer::Create();

        // Create the View
        CreateView(m_width, m_height);

        m_initialized = true;
    }

    void WebView::SetupConfig() {
        ultralight::Config config;
        
        // Cache path relative to executable
        std::filesystem::path exePath = Utils::PathHelper::GetExecutablePath();
        config.cache_path = ultralight::String(exePath.parent_path().string().c_str());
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

    void WebView::CreateView(uint32_t width, uint32_t height) {
        ultralight::ViewConfig viewConfig;
        viewConfig.is_transparent = true;
        viewConfig.is_accelerated = false; // CPU rendering

        m_view = m_renderer->CreateView(width, height, viewConfig, nullptr);

        // Setup Listeners
        m_viewListener = std::make_unique<WebViewViewListener>(this);
        m_view->set_view_listener(m_viewListener.get());

        m_loadListener = std::make_unique<WebViewLoadListener>(m_jsBridge);
        m_view->set_load_listener(m_loadListener.get());
    }

    void WebView::SetJSBridge(std::shared_ptr<Wudgine::JSBridge::JSBridge> bridge) {
        m_jsBridge = bridge;
        if (m_loadListener) {
            m_loadListener->SetBridge(bridge);
        }
    }

    void WebView::SetTextureUpdateCallback(OnTextureUpdateCallback callback) {
        m_textureCallback = callback;
    }

    void WebView::LoadUrl(const std::string& url) {
        if (!m_view) return;
        m_view->LoadURL(url.c_str());
    }

    void WebView::Resize(uint32_t width, uint32_t height) {
        m_width = width;
        m_height = height;
        if (m_view) {
            m_view->Resize(width, height);
        }
    }

    void WebView::Update(double deltaTime) {
        if (!m_view) return;

        // Call JS Update loop: window.Wudgine.UpdateUI(dt)
        // We use string stream to format the call safely
        std::ostringstream ss;
        ss << "if(window.Wudgine && window.Wudgine.UpdateUI) window.Wudgine.UpdateUI(" << deltaTime << ");";
        m_view->EvaluateScript(ss.str().c_str());
    }

    void WebView::Render() {
        if (m_renderer) {
            m_renderer->Update();
            m_renderer->Render();
        }
    }

    void WebView::SyncTexture() {
        if (!m_view || !m_textureCallback) return;

        ultralight::Surface* surface = m_view->surface();
        if (!surface) return;

        ultralight::BitmapSurface* bitmapSurface = static_cast<ultralight::BitmapSurface*>(surface);
        ultralight::RefPtr<ultralight::Bitmap> bitmap = bitmapSurface->bitmap();
        
        // Lock pixels to read safely
        auto lockedPixels = bitmap->LockPixelsSafe();
        
        if (lockedPixels.data()) {
             // Pass data back to Wudgine
            m_textureCallback(lockedPixels.data(), bitmap->width(), bitmap->height());
        }
    }
}