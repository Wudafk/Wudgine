#pragma once

namespace Wudgine::Window {

class iWindow {
public:
    virtual ~iWindow();

    virtual void Show();
    virtual void Hide();
    virtual void PollEvents();
    virtual bool ShouldClose();
    virtual void* GetNativeHandle();

    virtual void SetInputHost(void* inputHost) = 0;
    virtual void SetFocus(bool focused) = 0;

    int GetWidth() { return m_width;}
    int GetHeight() { return m_height;}


protected:
    int m_width;
    int m_height;

#if defined(__APPLE__)
    void* m_app_;
    void* m_window_;
    void* m_nativeHandle;
#elif defined(_WIN32)
    HWND m_hwnd_;
    HINSTANCE m_hInstance_;
    static LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
#endif
};

}