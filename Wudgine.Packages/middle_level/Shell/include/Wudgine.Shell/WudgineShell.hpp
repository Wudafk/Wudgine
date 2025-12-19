#pragma once

#include <iostream>
#include <functional>
#include "Wudgine.Render.Vulkan/Vulkan.hpp"
#include "Wudgine.Render/iRenderer.hpp"
#include "Wudgine.RenderGraph/iRenderGraph.hpp"
#include "Wudgine.Window/iWindow.hpp"
#include "Wudgine.Container/WudgineContainerContext.hpp"
#include "WudgineShellContext.hpp"
#include "Wudgine.Runtime/WudgineRuntime.hpp"


namespace Wudgine::Shell {

//using namespace Wudgine::Render;
    using namespace Wudgine::Render::Vulkan;
//using namespace Wudgine::RenderGraph;
    using namespace Wudgine::Window;
    using CreateNativeWindowFunction = std::function<std::shared_ptr<Wudgine::Window::iWindow>(size_t, size_t,
                                                                                                      std::string)>;


//    class WudgineRuntime2 {
//    public:
//        WudgineRuntime2() {} // Деструктор ~WudgineRuntime() {}
//    };

    class WudgineShell : public WudgineContainerContext, public std::enable_shared_from_this<WudgineContainerContext> {
    public:
        // Статическая фабричная функция для создания объекта
        static std::shared_ptr<WudgineShell> Create(std::shared_ptr<WudgineShellContext> p_wudgineShellContext) {
            // Здесь мы создаем объект и сразу же начинаем управлять им через shared_ptr
            auto shell = std::make_shared<WudgineShell>(p_wudgineShellContext);
            // Теперь объект управляется shared_ptr, и мы можем безопасно вызывать shared_from_this()
            shell->InitializeRuntime();
            return shell;
        }

        bool isAppReady;

//    WudgineShell();
        WudgineShell(std::shared_ptr<WudgineShellContext> p_wudgineShellContext);

        ~WudgineShell();

        void InitializeRuntime();

        void *InitializeAndGetNativeHandle(CreateNativeWindowFunction createWindow);

        void Init();
        void Run(const std::function<void()>& onRun, const std::function<void(double deltaTime)>& onUpdate);

        void WindowUpdate() override;

        bool ShouldClose() override {
            return false;
        }

        std::shared_ptr<iWindow> GetWindowPtr() override {
            return m_window;
        }

        iWindow *GetWindow() override {
            return m_window.get();
        }

        iRenderer *GetRenderer() override {
            return m_renderer.get();
        }

        iRenderGraph *GetRenderGraph() override {
            return m_renderGraph.get();
        }

        std::shared_ptr<iRenderer> GetRendererPtr() override {
            return m_renderer;
        }

        std::shared_ptr<iRenderGraph> GetRenderGraphPtr() override {
            return m_renderGraph;
        }

        std::shared_ptr<WudgineRuntime> getWudgineRuntime() {
            return m_wudgineRuntime;
        }

        iWindow *getWindow();

        std::shared_ptr<WudgineShellContext> m_wudgineShellContext;
        std::shared_ptr<WudgineContainerContext> m_wudgineContainerContext;
//
        std::shared_ptr<Wu::DI::DIContainer> m_diContainer;
        std::shared_ptr<iRenderer> m_renderer;
        std::shared_ptr<iRenderGraph> m_renderGraph;
        std::shared_ptr<iWindow> m_window;
//
////    std::shared_ptr<WudgineContainerContext> m_self;
        std::shared_ptr<WudgineRuntime> m_wudgineRuntime;

        void UpdateCefTexture(const void* buffer,
                              int width,
                              int height);

        int GetScreenWidth() {
            return m_window->GetWidth();
        }

        int GetScreenHeight() {
            return m_window->GetHeight();
        }
    };

}