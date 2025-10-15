#pragma once

#include "Application/iApplication.hpp"
#include "include/cef_browser.h"

class EditorApp final : iApplication {
public:
    ~EditorApp() override;
    void Run(CefRefPtr<CefBrowser> browser) override {}
};