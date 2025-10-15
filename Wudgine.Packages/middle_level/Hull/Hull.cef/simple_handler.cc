// Copyright (c) 2013 The Chromium Embedded Framework Authors. All rights
// reserved. Use of this source code is governed by a BSD-style license that
// can be found in the LICENSE file.

#include "simple_handler.h"

#include <sstream>
#include <string>
//#include "Debug/Debug.hpp"

#include "include/base/cef_callback.h"
#include "include/cef_app.h"
#include "include/cef_parser.h"
#include "include/views/cef_browser_view.h"
#include "include/views/cef_window.h"
#include "include/wrapper/cef_closure_task.h"
#include "include/wrapper/cef_helpers.h"
#include "Wudgine.Render.Vulkan/VulkanRenderer.hpp"

namespace {

    SimpleHandler *g_instance = nullptr;
    Wudgine::Render::Vulkan::VulkanRenderer *vulkanRenderer = nullptr;

// Returns a data: URI with the specified contents.
    std::string GetDataURI(const std::string &data, const std::string &mime_type) {
        return "data:" + mime_type + ";base64," +
               CefURIEncode(CefBase64Encode(data.data(), data.size()), false)
                       .ToString();
    }

}  // namespace


// Добавьте этот метод, чтобы роутер получал сообщения от рендерера
bool SimpleHandler::OnProcessMessageReceived(
        CefRefPtr<CefBrowser> browser,
        CefRefPtr<CefFrame> frame,
        CefProcessId source_process,
        CefRefPtr<CefProcessMessage> message) {
// ✅ Передаем сообщение роутеру для обработки.
    bool handled = m_messageRouter->OnProcessMessageReceived(browser, frame, source_process, message);
    if (handled) {
        LOG(INFO) << "Message handled by browser-side router";
        return true;
    }

    LOG(INFO) << "Message not handled by router: " << message->GetName().ToString();
    return false;
}

// ✅ Эти методы должны быть здесь, в SimpleHandler
bool SimpleHandler::OnQuery(
        CefRefPtr<CefBrowser> browser,
        CefRefPtr<CefFrame> frame,
        int64_t query_id,
        const CefString &request,
        bool persistent,
        CefRefPtr<Callback> response) {
    LOG(INFO) << "OnQuery called! Received request: " << request.ToString();
    // Обработайте запрос здесь
    response->Success("OK");


//    std::string jsCode = "updateUI({x: " + std::to_string(1) + ", y: " + std::to_string(2) + "});";
//    CefRefPtr<CefV8Context> context = frame->GetV8Context();
//    if (context.get()) {
//        context->Enter();
//        CefRefPtr<CefV8Value> retval;
//        CefRefPtr<CefV8Exception> exception;
//        // Выполняем JS-код
//        context->Eval(jsCode, CefString(), 0, retval, exception);
//        context->Exit();
//    }
    return true;
}

void SimpleHandler::OnQueryCanceled(
        CefRefPtr<CefBrowser> browser,
        CefRefPtr<CefFrame> frame,
        int64_t query_id) {
    LOG(INFO) << "Query canceled.";
}

SimpleHandler::SimpleHandler(
        std::shared_ptr<WudgineShell> p_wudgineShell,
//        WudgineShell* p_wudgineShell,
        bool is_alloy_style, bool is_osr)
        :
        is_alloy_style_(is_alloy_style),
        m_wudgineShell(p_wudgineShell),
        is_osr_(is_osr) {
    DCHECK(!g_instance);
    g_instance = this;

    CefMessageRouterConfig config;
    m_messageRouter = CefMessageRouterBrowserSide::Create(config);
    m_messageRouter->AddHandler(this, false);
}

SimpleHandler::~SimpleHandler() {
    g_instance = nullptr;
}

void SimpleHandler::GetViewRect(CefRefPtr<CefBrowser> browser, CefRect &rect) {
    if (is_osr_) {
//        auto window = m_wudgineShell->getWindow();
        // Return the size of the window you want to render.
        rect = CefRect(0, 0, m_wudgineShell->GetScreenWidth(), m_wudgineShell->GetScreenHeight());
//        rect = CefRect(0, 0, 800, 600);
//        rect = CefRect(0, 0, window->GetWidth(), window->GetHeight());
    }
}


// Предположим, вы хотите выполнить JS-код
void executeJavaScript(CefRefPtr<CefBrowser> browser, const CefString &code) {
    if (browser) {
        CefRefPtr<CefFrame> frame = browser->GetMainFrame();
        if (frame) {
            // 2. Создаем сообщение
            CefRefPtr<CefProcessMessage> message = CefProcessMessage::Create("ExecuteJavaScript");
            CefRefPtr<CefListValue> args = message->GetArgumentList();
            args->SetString(0, code);
            // 3. Отправляем его через фрейм
            frame->SendProcessMessage(PID_RENDERER, message);
            std::cout << "5 executeJavaScript" << std::endl;

        }
    }
}

void SimpleHandler::OnPaint(CefRefPtr<CefBrowser> browser,
                            PaintElementType type,
                            const CefRenderHandler::RectList &dirtyRects,
                            const void *buffer,
                            int width,
                            int height) {
    if (buffer && width > 0 && height > 0) {
        // Убедитесь, что эта строка появляется в вашем выводе
//        DEBUG::Log("OnPaint() received valid buffer: ") << width << "x" << height << Debug::End;
        m_wudgineShell->UpdateCefTexture(buffer, width, height);

        std::string jsCode = "updateUI({x: " + std::to_string(width) + ", y: " + std::to_string(height) + "});";
        executeJavaScript(browser, CefString(jsCode));

//        executeJavaScript(browser, "");

//        auto frame_ = browser->GetMainFrame();
//        if (!frame_ || !frame_->IsValid()) {
//
//        } else {
//
//            auto context = frame_->GetV8Context();
//            if (!context || !context->Enter()) {
//
//            } else {
//                std::cout << "1 aHA ASDW [] : " << std::endl;
//// Временный буфер
//                EntityPosition entities[2] = {
//                        {1.0f, 2.0f, 3.0f, 42},
//                        {4.0f, 5.0f, 6.0f, 84}};
//                size_t count = 2;
//
//                RenderBridge<EntityPosition> bridge(entities, count);
//                bridge.CallJS("updateEntities", frame_, context);
//            }
//        }

    } else {
        // Если вы видите этот лог, то проблема в CEF, а не в Vulkan
//        DEBUG::Log("OnPaint() received invalid buffer.") << Debug::End;
    }
    if (is_osr_) {
        // В этом блоке кода вы будете:
        // 1. Использовать `buffer` для обновления вашей Vulkan-текстуры.
        // 2. Это может включать маппинг памяти изображения Vulkan, копирование
        //    данных из `buffer` в отображенную память и размаппинг.
        //    Или использование буфера промежуточного хранения (staging buffer)
        //    для последующего копирования на GPU.
        // 3. После обновления текстуры, вы можете запланировать перерисовку
        //    этой текстуры в основном цикле рендеринга Vulkan.

        // Пример (псевдокод):
//        _vulkanRenderer->UpdateTextureFromBuffer(buffer, width, height);
//        _vulkanRenderer->DrawFrame();

        // Заметьте, что `OnPaint` вызывается в UI-потоке CEF.
        // Вам может потребоваться синхронизация с вашим потоком рендеринга Vulkan.
    }
}

// static
SimpleHandler *SimpleHandler::GetInstance() {
    return g_instance;
}

void SimpleHandler::OnTitleChange(CefRefPtr<CefBrowser> browser,
                                  const CefString &title) {
    CEF_REQUIRE_UI_THREAD();

    if (auto browser_view = CefBrowserView::GetForBrowser(browser)) {
        // Set the title of the window using the Views framework.
        CefRefPtr<CefWindow> window = browser_view->GetWindow();
        if (window) {
            window->SetTitle(title);
        }
    } else if (is_alloy_style_) {
        // Set the title of the window using platform APIs.
        PlatformTitleChange(browser, title);
    }
}

void SimpleHandler::OnAfterCreated(CefRefPtr<CefBrowser> browser) {
    CEF_REQUIRE_UI_THREAD();

//  // Sanity-check the configured runtime style.
//  CHECK_EQ(is_alloy_style_ ? CEF_RUNTIME_STYLE_ALLOY : CEF_RUNTIME_STYLE_CHROME,
//           browser->GetHost()->GetRuntimeStyle());
//
//  // Add to the list of existing browsers.
//  browser_list_.push_back(browser);
}

bool SimpleHandler::DoClose(CefRefPtr<CefBrowser> browser) {
    CEF_REQUIRE_UI_THREAD();

    // Closing the main window requires special handling. See the DoClose()
    // documentation in the CEF header for a detailed destription of this
    // process.
    if (browser_list_.size() == 1) {
        // Set a flag to indicate that the window close should be allowed.
        is_closing_ = true;
    }

    // Allow the close. For windowed browsers this will result in the OS close
    // event being sent.
    return false;
}

void SimpleHandler::OnBeforeClose(CefRefPtr<CefBrowser> browser) {
    CEF_REQUIRE_UI_THREAD();

    // Remove from the list of existing browsers.
    BrowserList::iterator bit = browser_list_.begin();
    for (; bit != browser_list_.end(); ++bit) {
        if ((*bit)->IsSame(browser)) {
            browser_list_.erase(bit);
            break;
        }
    }

    if (browser_list_.empty()) {
        // All browser windows have closed. Quit the application message loop.
        CefQuitMessageLoop();
    }
}

void SimpleHandler::OnLoadError(CefRefPtr<CefBrowser> browser,
                                CefRefPtr<CefFrame> frame,
                                ErrorCode errorCode,
                                const CefString &errorText,
                                const CefString &failedUrl) {
    CEF_REQUIRE_UI_THREAD();

    // Allow Chrome to show the error page.
    if (!is_alloy_style_) {
        return;
    }

    // Don't display an error for downloaded files.
    if (errorCode == ERR_ABORTED) {
        return;
    }

    // Display a load error message using a data: URI.
    std::stringstream ss;
    ss << "<html><body bgcolor=\"white\">"
          "<h2>Failed to load URL "
       << std::string(failedUrl) << " with error " << std::string(errorText)
       << " (" << errorCode << ").</h2></body></html>";

    frame->LoadURL(GetDataURI(ss.str(), "text/html"));
}

void SimpleHandler::ShowMainWindow() {
    if (!CefCurrentlyOn(TID_UI)) {
        // Execute on the UI thread.
        CefPostTask(TID_UI, base::BindOnce(&SimpleHandler::ShowMainWindow, this));
        return;
    }

    if (browser_list_.empty()) {
        return;
    }

    auto main_browser = browser_list_.front();

    if (auto browser_view = CefBrowserView::GetForBrowser(main_browser)) {
        // Show the window using the Views framework.
        if (auto window = browser_view->GetWindow()) {
            window->Show();
        }
    } else if (is_alloy_style_) {
        PlatformShowWindow(main_browser);
    }
}

void SimpleHandler::CloseAllBrowsers(bool force_close) {
    if (!CefCurrentlyOn(TID_UI)) {
        // Execute on the UI thread.
        CefPostTask(TID_UI, base::BindOnce(&SimpleHandler::CloseAllBrowsers, this,
                                           force_close));
        return;
    }

    if (browser_list_.empty()) {
        return;
    }

    BrowserList::const_iterator it = browser_list_.begin();
    for (; it != browser_list_.end(); ++it) {
        (*it)->GetHost()->CloseBrowser(force_close);
    }
}

#if !defined(OS_MAC)
void SimpleHandler::PlatformShowWindow(CefRefPtr<CefBrowser> browser) {
  NOTIMPLEMENTED();
}
#endif
