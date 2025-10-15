#pragma once
#include "include/cef_render_process_handler.h"

#include "include/wrapper/cef_message_router.h" // ✅ Добавьте этот заголовок

#include "include/cef_v8.h"

class MyRenderProcessHandler : public CefRenderProcessHandler {
public:
    MyRenderProcessHandler() {
        CefMessageRouterConfig config;
        m_messageRouter = CefMessageRouterRendererSide::Create(config);
    };
    ~MyRenderProcessHandler() override = default;

    bool OnProcessMessageReceived(
            CefRefPtr<CefBrowser> browser,
            CefRefPtr<CefFrame> frame,
            CefProcessId source_process,
            CefRefPtr<CefProcessMessage> message) override;

    void OnContextCreated(CefRefPtr<CefBrowser> browser,
                          CefRefPtr<CefFrame> frame,
                          CefRefPtr<CefV8Context> context) override;


private:
    CefRefPtr<CefMessageRouterRendererSide> m_messageRouter; // ✅ Добавьте член класса

IMPLEMENT_REFCOUNTING(MyRenderProcessHandler);
};