#pragma once

#include <Ultralight/Ultralight.h>
#include <Ultralight/String.h>
#include <iostream>

#include "AppCore/App.h"
#include "AppCore/JSHelpers.h"
#include "AppCore/Overlay.h"
#include "Debug/Debug.hpp"
#include "Wudgine.Window/Window.hpp"


class UltralightWindow : public Wudgine::Window::iWindow {
public:
    explicit UltralightWindow(ultralight::RefPtr<ultralight::Window> window) : m_window(window) {

    }

    void Show() override {}
    void Hide() override {}
    void PollEvents() override { }
    bool ShouldClose() override {return false;}
    void* GetNativeHandle() override {return m_window->native_handle();}

    void SetInputHost(void* inputHost) override {}; // Must be implemented
    void SetFocus(bool focused) override {};     // Must be implemented

private:
    ultralight::RefPtr<ultralight::Window> m_window;

};


namespace Wudgine::Hull {

    using namespace ultralight;
    static RefPtr<ultralight::Renderer> g_renderer;
    static RefPtr<ultralight::View> g_view;
    static RefPtr<ultralight::App> g_app;
    static RefPtr<Overlay> g_overlay;
    static RefPtr<ultralight::Window> g_window2;
    static std::shared_ptr<UltralightWindow> g_window3;

        static RefPtr<ultralight::View> g_inspectorView;
        static std::shared_ptr<Wudgine::Window::Window> g_window;

    // Он будет сообщать нам о событиях, связанных со страницей,
    // но не будет получать буфер рендера.
    class MyViewListener : public ultralight::ViewListener {
    public:

        virtual void OnChangeURL(ultralight::View *caller, const ultralight::String &url) override {
            std::cout << "-> Ultralight: OnChangeURL " << std::string(url.utf8().data()) << std::endl;

        }

        // OnAddConsoleMessage: Срабатывает при console.logполучении сообщения от JavaScript страницы.
        virtual void OnAddConsoleMessage(ultralight::View* caller,
                                   const ultralight::ConsoleMessage& message) override {
            DEBUG::Info(std::string("[JSListener]: ") + message.message().utf8().data());
            // DEBUG::Info(std::string("source: ") + message.source_id().utf8().data());
            // DEBUG::Info(std::string("line: ") + std::to_string(message.line_number()));
        }


        RefPtr<View> OnCreateInspectorView(ultralight::View *caller, bool is_local, const String &inspected_url) override {
            DEBUG::Info("1 OnCreateInspectorView inspected_url = " + std::string(inspected_url.utf8().data()));
            // 1. Получаем Renderer.

            ViewConfig view_config;
            view_config.is_transparent = true;
            view_config.is_accelerated = false;

            // 2. Создаем новый View.
            // Мы используем размер родительского View (или окна), чтобы он занимал все пространство.
            ultralight::RefPtr<ultralight::View> inspector_view = g_renderer->CreateView(
                caller->width(),
                caller->height(),
                view_config,
                nullptr
            );

            g_inspectorView = inspector_view;

            // 3. Загружаем UI Инспектора в новый View.
            // inspected_url будет иметь вид "file:///inspector/Main.html?..."
            inspector_view->LoadURL(inspected_url);

            // 4. Важно: Вы должны отобразить этот View!
            // Если вы используете окна, вам нужно создать новое окно и привязать к нему inspector_view.
            // std::cout << "Создано новое View для Инспектора. Его нужно отобразить в окне." << std::endl;

            // 5. Возвращаем RefPtr.
            return inspector_view;
        }
    };

}
