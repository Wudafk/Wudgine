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

    virtual int GetWidth() = 0;
    virtual int GetHeight() = 0;

protected:

#if defined(__APPLE__)
    void* m_app_;
    void* m_window_;
    void* m_nativeHandle;
#elif defined(_WIN32)
    void* m_app_;
    void* m_window_;
    void* m_nativeHandle;
#endif
};

}