#ifdef __APPLE__
#include "Wudgine.Window/Window.hpp" // Включаем наш чистый C++ заголовок
#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

using namespace Wudgine::Window;

@interface MyWindowDelegate : NSObject <NSWindowDelegate>
@end

@implementation MyWindowDelegate
- (BOOL)windowShouldClose:(id)sender {
    return YES;
}
@end

@interface MyView : NSView
@end

@implementation MyView

+ (Class)layerClass {
    return [CAMetalLayer class];
}

- (instancetype)initWithFrame:(NSRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        self.wantsLayer = YES;
        CAMetalLayer* metalLayer = [CAMetalLayer layer];
        metalLayer.device = MTLCreateSystemDefaultDevice();
        metalLayer.pixelFormat = MTLPixelFormatBGRA8Unorm;
        metalLayer.framebufferOnly = YES;
        self.layer = metalLayer;
    }
    return self;
}

@end

// --- Реализация C++-методов ---

void Window::SetInputHost(
        void* inputHost
) {
    m_browser_ = CefBrowser::CreateFromVoidPtr(inputHost);
}

Window::Window(int width, int height, const char* title) {
    // Используем __bridge_retained для правильного управления памятью
    m_app_ = (__bridge_retained void*)[NSApplication sharedApplication];
    NSApplication* app = (__bridge NSApplication*)m_app_;
    [app setActivationPolicy:NSApplicationActivationPolicyRegular];

    NSRect frame = NSMakeRect(0, 0, width, height);
    NSUInteger style = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskResizable;

    NSWindow* window = [[NSWindow alloc] initWithContentRect:frame
                                                   styleMask:style
                                                     backing:NSBackingStoreBuffered
                                                       defer:NO];
    m_window_ = (__bridge_retained void*)window;
    m_width = width;
    m_height = height;

    MyView* contentView = [[MyView alloc] initWithFrame:frame];
    [window setContentView:contentView];
    [window setDelegate:[[MyWindowDelegate alloc] init]];
    [window setTitle:[NSString stringWithUTF8String:title]];
    [window makeKeyAndOrderFront:nil];
    [app activateIgnoringOtherApps:YES];

    m_nativeHandle = (__bridge void*)contentView;
}


Window::~Window() {
    NSWindow* window = (__bridge_transfer NSWindow*)m_window_;
    [window close];
    // Объекты app_ и nativeHandle_ управляются ARC и не требуют явного release
}

void Window::Show() {
    NSWindow* window = (__bridge NSWindow*)m_window_;
    [window makeKeyAndOrderFront:nil];
}

void Window::Hide() {
    NSWindow* window = (__bridge NSWindow*)m_window_;
    [window orderOut:nil];
}

#import <Foundation/Foundation.h> // Make sure to include this header

void Window::PollEvents() {
    NSApplication* app = (__bridge NSApplication*)m_app_;
    NSWindow* window = (__bridge NSWindow*)m_window_;

    NSEvent* event;
    while ((event = [app nextEventMatchingMask:NSEventMaskAny
                                     untilDate:[NSDate distantPast]
                                        inMode:NSDefaultRunLoopMode
                                       dequeue:YES])) {

        if (m_browser_.get()) {

            CefRefPtr<CefBrowserHost> host = m_browser_->GetHost();
            CefMouseEvent mouseEvent;

            float windowHeight = [window frame].size.height;

            NSPoint locationInWindow = [event locationInWindow];
            mouseEvent.x = static_cast<int>(locationInWindow.x);
            mouseEvent.y = static_cast<int>(windowHeight - locationInWindow.y);

            switch ([event type]) {
                case NSEventTypeMouseMoved:
                case NSEventTypeMouseExited:
                case NSEventTypeMouseEntered:
                    host->SendMouseMoveEvent(mouseEvent, [event type] == NSEventTypeMouseExited);
                    break;
                case NSEventTypeLeftMouseDown:
                case NSEventTypeRightMouseDown:
                case NSEventTypeOtherMouseDown: {

                    CefBrowserHost::MouseButtonType type = MBT_LEFT;
                    if ([event buttonNumber] == 1) {
                        type = MBT_RIGHT;
                    } else if ([event buttonNumber] == 2) {
                        type = MBT_MIDDLE;
                    }
                    host->SendMouseClickEvent(mouseEvent, type, false, 1);
                    break;
                }
                case NSEventTypeLeftMouseUp:
                case NSEventTypeRightMouseUp:
                case NSEventTypeOtherMouseUp: {
                    CefBrowserHost::MouseButtonType type = MBT_LEFT;
                    if ([event buttonNumber] == 1) {
                        type = MBT_RIGHT;
                    } else if ([event buttonNumber] == 2) {
                        type = MBT_MIDDLE;
                    }
                    host->SendMouseClickEvent(mouseEvent, type, true, 1);
                    break;
                }
                case NSEventTypeScrollWheel: {
                    host->SendMouseWheelEvent(mouseEvent, static_cast<int>([event scrollingDeltaX]), static_cast<int>([event scrollingDeltaY]));
                    break;
                }
                case NSEventTypeKeyDown: {
                    CefKeyEvent keyEvent;
                    keyEvent.type = KEYEVENT_RAWKEYDOWN;
                    keyEvent.native_key_code = [event keyCode];
                    keyEvent.windows_key_code = [event keyCode];
                    host->SendKeyEvent(keyEvent);

                    if ([event charactersIgnoringModifiers].length > 0) {
                        keyEvent.type = KEYEVENT_CHAR;
                        keyEvent.character = [[event charactersIgnoringModifiers] characterAtIndex:0];
                        host->SendKeyEvent(keyEvent);
                    }
                    break;
                }
                case NSEventTypeKeyUp: {
                    CefKeyEvent keyEvent;
                    keyEvent.type = KEYEVENT_KEYUP;
                    keyEvent.native_key_code = [event keyCode];
                    keyEvent.windows_key_code = [event keyCode];
                    host->SendKeyEvent(keyEvent);
                    break;
                }
            }
        }
        [app sendEvent:event];
        [app updateWindows];
    }
}

void* Window::GetNativeHandle() {
    return m_nativeHandle;
}
bool Window::ShouldClose() {
    NSWindow* window = (__bridge NSWindow*)m_window_;
    return [window isVisible] == NO;
}

#endif