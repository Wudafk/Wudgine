#pragma once

#include <string>
#include <memory>
#include <functional>
#include <Ultralight/RefPtr.h>
#include <Ultralight/Renderer.h>
#include <Ultralight/View.h>

#include "Wudgine.Asset.Texture/Types/TextureAsset.hpp"
#include "Wudgine.Render/iTextureManager.hpp"
#include <Wudgine.Render/iMaterialManager.hpp>

#include "Wudgine.Window/iWindow.hpp"
#include "ECS/Entity/EntityManager.hpp"

// Предварительные объявления для минимизации инклюдов
namespace ultralight {
    class Logger;
    class LoadListener;
    class ViewListener;
    class SurfaceListener;
}

namespace Wudgine::JSBridge { class JSBridge; }

namespace Wudgine::UI {

    class WebViewImpl {
    public:
        // Callback для передачи пикселей в Shell/Renderer
        using OnTextureUpdateCallback = std::function<void(const void*, uint32_t, uint32_t)>;

        explicit WebViewImpl(std::string url);
        ~WebViewImpl();

        // Инициализация ресурсов Ultralight
        void Initialize(std::shared_ptr<Wudgine::Window::iWindow> window, std::shared_ptr<ECS::EntityManager> entityManager, std::shared_ptr<Render::iTextureManager> textureManager, std::shared_ptr<Render::iMaterialManager> materialManager);

        // Жизненный цикл
        void Update(double deltaTime);
        void Render();

        // Управление состоянием
        void LoadUrl(const std::string& url);
        void Resize(uint32_t width, uint32_t height);
        void SyncTexture();

        Asset::Material::MaterialId GetMaterialId() const { return m_webViewMaterialId; }

        // Настройка
        void SetTextureUpdateCallback(OnTextureUpdateCallback callback) { m_textureCallback = callback; }

        // Геттеры
        const std::shared_ptr<Wudgine::JSBridge::JSBridge> GetJSBridge() const;

        uint32_t GetWidth() const { return m_width; }
        uint32_t GetHeight() const { return m_height; }
        ultralight::RefPtr<ultralight::View> GetView() const { return m_view; }

        void UnlockPixels() const;

        const void* GetPixels() const;
        uint32_t GetTextureHandle() const { return m_textureHandle; }
        void SetTextureHandle(uint32_t handle) { m_textureHandle = handle; }

    private:
        Wudgine::Asset::Texture::TextureId m_webViewTextureId;
        Asset::Material::MaterialId m_webViewMaterialId;
        uint32_t m_textureHandle = 0; // ID текстуры в Вулкане

        void SetupConfig();
        void CreateView(uint32_t width, uint32_t height);

        std::string m_url;
        uint32_t m_width = 1;
        uint32_t m_height = 1;
        bool m_initialized = false;

        ultralight::RefPtr<ultralight::Renderer> m_renderer;
        ultralight::RefPtr<ultralight::View> m_view;

        // Владение слушателями (SOLID: вынесены из интерфейса в реализацию)
        std::unique_ptr<ultralight::Logger> m_logger;
        std::unique_ptr<ultralight::LoadListener> m_loadListener;
        std::unique_ptr<ultralight::ViewListener> m_viewListener;
        // std::unique_ptr<ultralight::SurfaceListener> m_surfaceListener;

        std::shared_ptr<Wudgine::JSBridge::JSBridge> m_jsBridge;
        std::shared_ptr<Window::iWindow> m_window;
        std::shared_ptr<Render::iTextureManager> m_textureManager;
        std::shared_ptr<Render::iMaterialManager> m_materialManager;

        OnTextureUpdateCallback m_textureCallback;
    };
}