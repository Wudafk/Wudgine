#pragma once

#include "ECS/System/iSystem.hpp"
#include <ECS/System/SystemState.hpp>

#include "Wudgine.Graphics/components/Viewport.hpp"
#include "Wudgine.Graphics/components/ViewportWebViewTarget.hpp"
#include "Wudgine.Window/iWindow.hpp"
#include <Wudgine.Graphics/systemGroups/BeginRenderSystemGroup.hpp>

namespace Wudgine::Graphics {
    using namespace ECS;
    // Используем Filter с With для начального захвата сущностей
    class ViewportRegistrationSystem : public iSystem<Sorting<UpdateInGroup<Wudgine::Graphics::BeginRenderSystemGroup>>,
        Filter<With<Wudgine::Graphics::Viewport, Wudgine::Graphics::ViewportWebViewTarget>>,
        Constructor<Window::iWindow>
    > {
    public:
        explicit ViewportRegistrationSystem(std::shared_ptr<Window::iWindow> p_window)
            : m_window(std::move(p_window)) {}

        void Update(double dt, const SystemState &state, Entity entity,
                    const Viewport &viewport, const ViewportWebViewTarget &target) {

            // Проверяем, зарегистрирована ли уже эта сущность в окне.
            // Если вы добавите в Window метод IsRegistered(entity),
            // то вызов будет происходить только один раз.
            if (!m_window->IsViewportRegistered(entity)) {

                m_window->SetSystemManager(state.systemManagerPtr);
                m_window->SetEntityManager(state.entityManagerPtr);
                m_window->RegisterViewportEntity(entity);
            }
        }

    private:
        std::shared_ptr<Window::iWindow> m_window;
    };
}