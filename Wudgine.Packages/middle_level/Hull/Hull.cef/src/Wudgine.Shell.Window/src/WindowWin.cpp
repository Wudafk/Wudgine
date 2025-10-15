//#ifdef _WIN32
//#include "PlatformWindow.h"
//
//using namespace Wudgine::Shell::Window;
//
//PlatformWindow::PlatformWindow(int width, int height, const char* title) {
//    hInstance_ = GetModuleHandle(nullptr);
//
//    WNDCLASS wc = {};
//    wc.lpfnWndProc = WndProc;
//    wc.hInstance = hInstance_;
//    wc.lpszClassName = "NovaWindowClass";
//    RegisterClass(&wc);
//
//    hwnd_ = CreateWindowEx(0, wc.lpszClassName, title,
//        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
//        width, height, nullptr, nullptr, hInstance_, nullptr);
//}
//
//PlatformWindow::~PlatformWindow() {
//    DestroyWindow(hwnd_);
//}
//
//void PlatformWindow::Show() {
//    ShowWindow(hwnd_, SW_SHOW);
//}
//
//void PlatformWindow::Hide() {
//    ShowWindow(hwnd_, SW_HIDE);
//}
//
//void PlatformWindow::PollEvents() {
//    MSG msg;
//    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
//        TranslateMessage(&msg);
//        DispatchMessage(&msg);
//    }
//}
//
//LRESULT CALLBACK PlatformWindow::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
//    if (msg == WM_DESTROY) PostQuitMessage(0);
//    return DefWindowProc(hwnd, msg, wParam, lParam);
//}
//
//void* PlatformWindow::GetNativeHandle() {
//    return hwnd_;
//}
//#endif
