#include "MyRenderProcessHandler.hpp"
#include <iostream>
#include "RenderBridge.hpp"
#include "include/base/cef_logging.h"
#include "include/cef_v8.h"

struct EntityPosition {
    float x;
    float y;
    float z;
    uint32_t id;
};

void MyRenderProcessHandler::OnContextCreated(CefRefPtr<CefBrowser> browser,
                                              CefRefPtr<CefFrame> frame,
                                              CefRefPtr<CefV8Context> context) {


    LOG(INFO) << "CefMessageRouterRendererSide created window.cefQuery";
    m_messageRouter->OnContextCreated(browser, frame, context);
//    CefRefPtr<CefV8Value> object = context->GetGlobal();
//
//
//
//    CefRefPtr<CefV8Handler> handler = new V8Handler();
//
//
//
//// Bind test functions.
//
//    object->SetValue(kGetPerfTests,
//
//                     CefV8Value::CreateFunction(kGetPerfTests, handler),
//
//                     V8_PROPERTY_ATTRIBUTE_READONLY);
//
//    object->SetValue(kRunPerfTest,
//
//                     CefV8Value::CreateFunction(kRunPerfTest, handler),
//
//                     V8_PROPERTY_ATTRIBUTE_READONLY);
//
//    object->SetValue(kPerfTestReturnValue,
//
//                     CefV8Value::CreateFunction(kPerfTestReturnValue, handler),
//
//                     V8_PROPERTY_ATTRIBUTE_READONLY);

//    std::string jsCode = "updateUI({x: " + std::to_string(1) + ", y: " + std::to_string(2) + "});";
//
//    context->Enter();
//    CefRefPtr<CefV8Value> retval;
//    CefRefPtr<CefV8Exception> exception;
//    // Выполняем JS-код
//    context->Eval(jsCode, CefString(), 0, retval, exception);
//    context->Exit();

}

bool MyRenderProcessHandler::OnProcessMessageReceived(
        CefRefPtr<CefBrowser> browser,
        CefRefPtr<CefFrame> frame,
        CefProcessId source_process,
        CefRefPtr<CefProcessMessage> message) {
    bool handled = m_messageRouter->OnProcessMessageReceived(browser, frame, source_process, message);

    if (handled) {
        return true;
    }

    // ✅ НОВАЯ ЛОГИКА ДЛЯ СООБЩЕНИЙ С БРАУЗЕРА
    if (message->GetName() == "ExecuteJavaScript") {
        CefRefPtr<CefListValue> args = message->GetArgumentList();
        CefString dataJson = args->GetString(0);

//        std::string jsCode = "updateUI(" + dataJson.ToString() + ");";
        LOG(INFO) << "1 MyRenderProcessHandler::OnProcessMessageReceived message = " << message << "; message->GetName() = " << message->GetName() << "; dataJson = " << dataJson;

        // ✅ Теперь мы в правильном процессе! Выполняем JS.
        CefRefPtr<CefV8Context> context = frame->GetV8Context();
        if (context.get()) {
//            context->Enter();
//            CefRefPtr<CefV8Value> retval;
//            CefRefPtr<CefV8Exception> exception;
//            context->Eval(dataJson, CefString(), 0, retval, exception);

            EntityPosition entities[2] = {
                    {1.0f, 2.0f, 3.0f, 42},
                    {4.0f, 5.0f, 6.0f, 84}};
            size_t count = 2;

            RenderBridge<EntityPosition> bridge(entities, count);
            bridge.CallJS("updateEntities", frame, context);
//            context->Exit();
        }

        return true;
    }


    // Если сообщение не было обработано роутером, можно обработать его здесь.
    // ...

    return false;
//
//    if (source_process == PID_RENDERER && message->GetName() == "ipc_message") {
//        LOG(INFO) << "Received 'ipc_message' from renderer.";
//    }

//    if (source_process == PID_RENDERER && message->GetName() == "ipc_message") {
//        CefRefPtr<CefDictionaryValue> dict = message->GetArgumentList()->GetDictionary(0);
//        if (dict->HasKey("event") && dict->GetString("event") == "ready") {
//
//
//            // ✅ Теперь мы в правильном процессе! Можно работать с V8.
//            CefRefPtr<CefV8Context> context = frame->GetV8Context();
//            if (context.get()) {
//                std::string jsCode = "updateUI({x: " + std::to_string(1) + ", y: " + std::to_string(2) + "});";
//
//                context->Enter();
//                CefRefPtr<CefV8Value> retval;
//                CefRefPtr<CefV8Exception> exception;
//                // Выполняем JS-код
//                context->Eval(jsCode, CefString(), 0, retval, exception);
//                context->Exit();
//            }
//            // ✅ Теперь мы знаем, что JS готов!
//            // Можно начать отправлять сообщения с данными.
////            CEF_LOG(INFO) << "JavaScript is ready. Starting data stream.";
//        }
//    }
    return false;

//    LOG(cef::logging::LOG_INFO) << "1 OnProcessMessageReceived";
//    std::cout << "1 OnProcessMessageReceived" << std::endl;

//    if (message->GetName() == "ExecuteJavaScript") {
//        std::cout << "2 OnProcessMessageReceived" << std::endl;

    CefRefPtr<CefListValue> args = message->GetArgumentList();
    CefString code = args->GetString(0);

    // ✅ Теперь мы в правильном процессе! Можно работать с V8.
    CefRefPtr<CefV8Context> context = frame->GetV8Context();
    if (context.get()) {
//            std::cout << "3 OnProcessMessageReceived" << std::endl;
//
//            EntityPosition entities[2] = {
//                    {1.0f, 2.0f, 3.0f, 42},
//                    {4.0f, 5.0f, 6.0f, 84}};
//            size_t count = 2;
//            std::cout << "3 OnProcessMessageReceived" << std::endl;
//
//            RenderBridge <EntityPosition> bridge(entities, count);
//            bridge.CallJS("updateEntities", frame, context);
//            std::cout << "4 OnProcessMessageReceived" << std::endl;

        context->Enter();
        CefRefPtr<CefV8Value> retval;
        CefRefPtr<CefV8Exception> exception;
        // Выполняем JS-код
        context->Eval(code, CefString(), 0, retval, exception);
        context->Exit();
    }
    return true;
//    }
//    return false;
}
