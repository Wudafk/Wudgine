#pragma once

#include <Ultralight/Ultralight.h>
#include <Ultralight/String.h>
#include <iostream>

#include "Wudgine.JSBridge/JSBridge.hpp"

namespace Wudgine::Hull {

    using namespace ultralight;


    class MyLoadListener : public ultralight::LoadListener {
    public:
        MyLoadListener(std::shared_ptr<Wudgine::JSBridge::JSBridge> jsBridge) : m_jsBridge(jsBridge) {
            Wu::DI::DIContainer::GetShared()->Register(jsBridge);
        }
        virtual void OnDOMReady(ultralight::View *caller,
                                uint64_t frame_id,
                                bool is_main_frame,
                                const String &url) override {
            std::cout << "-> Ultralight: DOM is ready for page: " << std::string(url.utf8().data()) << std::endl;
            // caller->CreateLocalInspectorView();
        }

        // OnAddConsoleMessage: Срабатывает при console.logполучении сообщения от JavaScript страницы.
        virtual void OnWindowObjectReady(ultralight::View* caller, uint64_t frame_id, bool is_main_frame,
                                         const String& url) override {
            m_jsBridge->SetupView(caller); // SetupView должен быть после Shell->Init
        }
    private:
        std::shared_ptr<Wudgine::JSBridge::JSBridge> m_jsBridge;
    };

}
