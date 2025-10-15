#pragma once

#include "include/cef_base.h" // Для CefRefPtr
#include "include/cef_browser.h" // Для CefRefPtr

#include "Wudgine.Shell.Window/iWindow.hpp"

namespace Wudgine::Shell::Window {

class Window : public iWindow {
public:
    Window(int width, int height, const char* title);
    ~Window();

    void Show() override;
    void Hide() override;
    void PollEvents() override;
    bool ShouldClose() override;
    void* GetNativeHandle() override;

    void SetBrowser(CefRefPtr<CefBrowser> m_browser);
private:
    CefRefPtr<CefBrowser> m_browser_;
};

}