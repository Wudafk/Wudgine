#pragma once

#include "ECS/System/iSystem.hpp"
#include <ECS/Entity/EntityManager.hpp>
#include <ECS/System/SystemState.hpp>
#include <Wudgine.Graphics/systemGroups/BeginRenderSystemGroup.hpp>

#include "Wudgine.Graphics/components/WebView.hpp"
#include "Wudgine.UI/WebViewImpl.hpp"

namespace Wudgine::Graphics {
    class WebViewSystem : public iSystem<Sorting<UpdateInGroup<Wudgine::Graphics::BeginRenderSystemGroup> >,
                Filter<With<Wudgine::Graphics::WebView> >, Constructor<Window::iWindow, Render::iTextureManager,
                    Render::iMaterialManager> > {
    public:
        explicit WebViewSystem(
            std::shared_ptr<Window::iWindow> p_window,
            std::shared_ptr<Render::iTextureManager> p_textureManager,
            std::shared_ptr<Render::iMaterialManager> p_materialManager
        ) : m_window(std::move(p_window)),
            m_textureManager(std::move(p_textureManager)),
            m_materialManager(std::move(p_materialManager)) {
        }

        Wudgine::UI::WebViewImpl *GetImpl(Entity entity, std::shared_ptr<EntityManager> entityManager) {
            // std::cout << "1 WebViewSystem" << std::endl;

            auto it = m_impls.find(entity);
            // std::cout << "2 WebViewSystem" << std::endl;
            if (it != m_impls.end()) {
                // std::cout << "2-1 WebViewSystem" << std::endl;

                return it->second.get();
            }
            // std::cout << "3 WebViewSystem" << std::endl;

            // Если реализации нет, но компонент существует — создаем немедленно
            if (entityManager->hasComponent<Wudgine::Graphics::WebView>(entity)) {
                // std::cout << "3-1 WebViewSystem" << std::endl;

                auto &data = entityManager->getComponent<Wudgine::Graphics::WebView>(entity);
                // std::cout << "3-2 WebViewSystem" << std::endl;

                auto impl = std::make_unique<Wudgine::UI::WebViewImpl>(data.url);
                // std::cout << "3-3 WebViewSystem" << std::endl;

                impl->Initialize(m_window, entityManager, m_textureManager, m_materialManager);
                // std::cout << "3-4 WebViewSystem" << std::endl;

                Wudgine::UI::WebViewImpl *ptr = impl.get();
                // std::cout << "3-5 WebViewSystem" << std::endl;

                m_impls[entity] = std::move(impl);
                // std::cout << "3-6 WebViewSystem" << std::endl;

                return ptr;
            }
            // std::cout << "4 WebViewSystem" << std::endl;

            return nullptr;
        }

        void Update(double dt, const SystemState &state, Entity entity, const Wudgine::Graphics::WebView &webView) {
            // std::cout << "-1 WebViewSystem" << std::endl;

            // Просто вызываем GetImpl, чтобы гарантировать существование объекта
            auto *impl = GetImpl(entity, state.entityManagerPtr);
            // std::cout << "0 WebViewSystem" << std::endl;

            if (impl) {
                impl->Update(dt);
            }
        }

    private:
        std::shared_ptr<Window::iWindow> m_window;
        std::shared_ptr<Render::iTextureManager> m_textureManager;
        std::shared_ptr<Render::iMaterialManager> m_materialManager;

        std::unordered_map<Entity, std::unique_ptr<Wudgine::UI::WebViewImpl> > m_impls;
    };
}
