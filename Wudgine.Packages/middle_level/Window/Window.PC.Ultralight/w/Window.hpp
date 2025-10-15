#pragma once

#include "Wudgine.Window/iWindow.hpp"
#include <Ultralight/Ultralight.h>

namespace Wudgine::Window {

class Window : public iWindow {
public:
    Window(int width, int height, const char* title);
    ~Window() override;

    void Show() override;
    void Hide() override;
    void PollEvents() override;
    bool ShouldClose() override;
    void* GetNativeHandle() override;

    void SetInputHost(void* inputHost) override;
    void SetFocus(bool focused) override;
private:
    ultralight::RefPtr<ultralight::View> m_inputHost;
};

}