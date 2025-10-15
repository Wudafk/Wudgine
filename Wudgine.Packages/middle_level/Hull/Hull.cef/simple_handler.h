// Copyright (c) 2013 The Chromium Embedded Framework Authors. All rights
// reserved. Use of this source code is governed by a BSD-style license that
// can be found in the LICENSE file.

#ifndef CEF_TESTS_CEFSIMPLE_SIMPLE_HANDLER_H_
#define CEF_TESTS_CEFSIMPLE_SIMPLE_HANDLER_H_

#include <list>

#include "include/cef_client.h"
#include "include/cef_render_process_handler.h"
//#include "src/VulkanAPI/VulkanRenderer.h"
//#include "RenderBridge.hpp"
#include "FramePusher.hpp"
#include "Wudgine.Shell/WudgineShell.hpp"

#include "include/cef_app.h"
#include "include/base/cef_logging.h"
#include "include/cef_process_message.h"
#include "include/wrapper/cef_message_router.h"

using namespace Wudgine::Shell;

class SimpleHandler : public CefClient,
                      public CefDisplayHandler,
                      public CefLifeSpanHandler,
                      public CefLoadHandler,
                      public CefRenderHandler,
                      public CefMessageRouterBrowserSide::Handler {
 public:
  explicit SimpleHandler(
          std::shared_ptr<WudgineShell> p_wudgineShell,
          bool is_alloy_style, bool is_osr = false);
  ~SimpleHandler() override;

  CefRefPtr<CefRenderHandler> GetRenderHandler() override { return this; }
    // CefRenderHandler methods:
    void GetViewRect(CefRefPtr<CefBrowser> browser, CefRect& rect) override;
    void OnPaint(CefRefPtr<CefBrowser> browser,
                 PaintElementType type,
                 const CefRenderHandler::RectList& dirtyRects,
                 const void* buffer,
                 int width,
                 int height) override;


    bool OnQuery(
            CefRefPtr<CefBrowser> browser,
            CefRefPtr<CefFrame> frame,
            int64_t query_id,
            const CefString& request, // ✅ Здесь будет ваш JSON-запрос из JS
            bool persistent,
            CefRefPtr<Callback> response) override;
    void OnQueryCanceled(
            CefRefPtr<CefBrowser> browser,
            CefRefPtr<CefFrame> frame,
            int64_t query_id) override;

  // Provide access to the single global instance of this object.
  static SimpleHandler* GetInstance();

  // CefClient methods:
//  CefRefPtr<CefDisplayHandler> GetDisplayHandler() override { return this; }
//  CefRefPtr<CefLifeSpanHandler> GetLifeSpanHandler() override { return this; }
//  CefRefPtr<CefLoadHandler> GetLoadHandler() override { return this; }

  // CefDisplayHandler methods:
  void OnTitleChange(CefRefPtr<CefBrowser> browser,
                     const CefString& title) override;

  // CefLifeSpanHandler methods:
  void OnAfterCreated(CefRefPtr<CefBrowser> browser) override;
  bool DoClose(CefRefPtr<CefBrowser> browser) override;
  void OnBeforeClose(CefRefPtr<CefBrowser> browser) override;

  // CefLoadHandler methods:
  void OnLoadError(CefRefPtr<CefBrowser> browser,
                   CefRefPtr<CefFrame> frame,
                   ErrorCode errorCode,
                   const CefString& errorText,
                   const CefString& failedUrl) override;

    bool OnProcessMessageReceived(
            CefRefPtr<CefBrowser> browser,
            CefRefPtr<CefFrame> frame,
            CefProcessId source_process,
            CefRefPtr<CefProcessMessage> message) override;

  void ShowMainWindow();

  // Request that all existing browser windows close.
  void CloseAllBrowsers(bool force_close);

  bool IsClosing() const { return is_closing_; }

 private:
    CefRefPtr<CefMessageRouterBrowserSide> m_messageRouter; // ✅ Добавьте член класса

    //    VulkanRenderer _vulkanRenderer;
  // Platform-specific implementation.
  void PlatformTitleChange(CefRefPtr<CefBrowser> browser,
                           const CefString& title);
  void PlatformShowWindow(CefRefPtr<CefBrowser> browser);

  // True if this client is Alloy style, otherwise Chrome style.
  const bool is_alloy_style_;

  // List of existing browser windows. Only accessed on the CEF UI thread.
  typedef std::list<CefRefPtr<CefBrowser>> BrowserList;
  BrowserList browser_list_;

  bool is_closing_ = false;

    std::shared_ptr<WudgineShell> m_wudgineShell;
    const bool is_osr_;

  // Include the default reference counting implementation.
  IMPLEMENT_REFCOUNTING(SimpleHandler);
};

#endif  // CEF_TESTS_CEFSIMPLE_SIMPLE_HANDLER_H_
