// Copyright (c) 2013 The Chromium Embedded Framework Authors. All rights
// reserved. Use of this source code is governed by a BSD-style license that
// can be found in the LICENSE file.

#ifndef CEF_TESTS_CEFSIMPLE_SIMPLE_APP_H_
#define CEF_TESTS_CEFSIMPLE_SIMPLE_APP_H_

#include "include/cef_app.h"
#include "MyRenderProcessHandler.hpp"
#include <iostream>

// Implement application-level callbacks for the browser process.
class SimpleApp : public CefApp, public CefBrowserProcessHandler {
 public:
  SimpleApp(): m_renderProcessHandler(new MyRenderProcessHandler()) {}

    // CefApp methods:
    CefRefPtr<CefBrowserProcessHandler> GetBrowserProcessHandler() override {
        LOG(INFO) << "1 GetBrowserProcessHandler";
        return this;
    }

    // CefApp methods:
    CefRefPtr<CefRenderProcessHandler> GetRenderProcessHandler() override {
        LOG(INFO) << "1 GetRenderProcessHandler";
        return m_renderProcessHandler;
    }

  // CefBrowserProcessHandler methods:
  void OnContextInitialized() override;
#if defined(CEF_IS_BROWSER_PROCESS)
  CefRefPtr<CefClient> GetDefaultClient() override;
#endif
 private:
    CefRefPtr<MyRenderProcessHandler> m_renderProcessHandler;
  // Include the default reference counting implementation.
  IMPLEMENT_REFCOUNTING(SimpleApp);
};

#endif  // CEF_TESTS_CEFSIMPLE_SIMPLE_APP_H_
