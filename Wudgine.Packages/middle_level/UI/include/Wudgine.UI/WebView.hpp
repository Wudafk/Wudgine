#pragma once

#include <memory>
#include <string>
#include <functional>
#include <Ultralight/Ultralight.h>
#include "Wudgine.JSBridge/JSBridge.hpp"

namespace Wudgine::UI {

    // Defined to keep header clean from listener details
    class WebViewLoadListener;
    class WebViewViewListener;
    class WebViewLogger;

    class WebView {
    public:
        // Callback type for when the texture is ready to be copied to the GPU
        using OnTextureUpdateCallback = std::function<void(const void* pixels, int width, int height)>;

        WebView(uint32_t width, uint32_t height);
        ~WebView();

        // Initialize Ultralight Engine
        void Initialize();

        // Navigation
        void LoadUrl(const std::string& url);

        // Input / System Integration
        void Resize(uint32_t width, uint32_t height);

        // Main Loop steps
        void Update(double deltaTime); // Updates JS logic
        void Render();                 // Renders HTML to internal Bitmap
        void SyncTexture();            // Locks pixels and calls callback

        // Setters for Dependencies
        void SetJSBridge(std::shared_ptr<Wudgine::JSBridge::JSBridge> bridge);
        void SetTextureUpdateCallback(OnTextureUpdateCallback callback);

        // Getters
        ultralight::RefPtr<ultralight::View> GetUnderlyingView() const { return m_view; }
        ultralight::RefPtr<ultralight::Renderer> GetRenderer() const { return m_renderer; }

    private:
        void SetupConfig();
        void CreateView(uint32_t width, uint32_t height);

        // State
        uint32_t m_width;
        uint32_t m_height;
        bool m_initialized = false;

        // Ultralight Core
        ultralight::RefPtr<ultralight::Renderer> m_renderer;
        ultralight::RefPtr<ultralight::View> m_view;
        ultralight::RefPtr<ultralight::View> m_inspectorView;

        // Listeners (Ownership)
        std::unique_ptr<WebViewLogger> m_logger;
        std::unique_ptr<WebViewLoadListener> m_loadListener;
        std::unique_ptr<WebViewViewListener> m_viewListener;

        // External Dependencies
        std::shared_ptr<Wudgine::JSBridge::JSBridge> m_jsBridge;
        OnTextureUpdateCallback m_textureCallback;
    };
}