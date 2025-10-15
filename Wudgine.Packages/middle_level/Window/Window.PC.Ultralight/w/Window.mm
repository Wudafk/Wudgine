#ifdef __APPLE__
#include "Wudgine.Window/Window.hpp" // Включаем наш чистый C++ заголовок
#import <Cocoa/Cocoa.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

using namespace Wudgine::Window;

@interface MyWindowDelegate : NSObject <NSWindowDelegate>
{
    // Добавляем переменную-член для хранения указателя на C++ объект Window
    // (Используем прямой raw pointer)
    Window* m_cppWindow;
}
// Новый инициализатор для передачи указателя на C++ объект
- (instancetype)initWithCppWindow:(Window*)window;
@end

@implementation MyWindowDelegate
// Новый метод инициализации
- (instancetype)initWithCppWindow:(Window*)window {
    self = [super init];
    if (self) {
        m_cppWindow = window;
    }
    return self;
}

- (BOOL)windowShouldClose:(id)sender {
    return YES;
}

- (void)windowDidBecomeKey:(NSNotification *)notification {
    // Окно получило фокус (стало key window)
    if (m_cppWindow) {
        m_cppWindow->SetFocus(true);
    }
}

- (void)windowDidResignKey:(NSNotification *)notification {
    // Окно потеряло фокус
    if (m_cppWindow) {
        m_cppWindow->SetFocus(false);
    }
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
    m_inputHost = static_cast<ultralight::View*>(inputHost);
    SetFocus(true);
}
void Window::SetFocus(bool focused) {
    if (m_inputHost) {
        // Уведомить Ultralight о том, что окно получило/потеряло фокус ввода
        m_inputHost->Focus();
    }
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
    MyWindowDelegate* delegate = [[MyWindowDelegate alloc] initWithCppWindow:this];
    [window setDelegate:delegate];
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

// Функция для преобразования нативных флагов Cocoa в модификаторы Ultralight
// Функция для преобразования нативных флагов Cocoa в модификаторы Ultralight
// Функция для преобразования нативных флагов Cocoa в модификаторы Ultralight
unsigned int getUltralightModifiers(NSUInteger cocoaFlags) {
    unsigned int ulFlags = 0;

    // Shift
    if (cocoaFlags & NSEventModifierFlagShift) {
        ulFlags |= ultralight::KeyEvent::kMod_ShiftKey;
    }

    // Control (Ctrl)
    if (cocoaFlags & NSEventModifierFlagControl) {
        ulFlags |= ultralight::KeyEvent::kMod_CtrlKey;
    }

    // Option (Alt)
    if (cocoaFlags & NSEventModifierFlagOption) {
        ulFlags |= ultralight::KeyEvent::kMod_AltKey;
    }

    // Command (Meta)
    if (cocoaFlags & NSEventModifierFlagCommand) {
        ulFlags |= ultralight::KeyEvent::kMod_MetaKey;
    }

    // ! УДАЛЕНО: Обработка CapsLock, чтобы избежать ошибки компиляции !

    return ulFlags;
}

#import <Foundation/Foundation.h> // Make sure to include this header

void Window::PollEvents() {
    NSApplication* app = (__bridge NSApplication*)m_app_;
    NSWindow* window = (__bridge NSWindow*)m_window_;
    NSView* contentView = (__bridge NSView*)m_nativeHandle; // <-- Получаем ссылку на MyView

    bool isKey = [window isKeyWindow];
    SetFocus(true); // Вызываем наш C++ метод SetFocus, который вызывает m_inputHost->Focus(isKey)
    if (m_inputHost) {
        m_inputHost->Focus();
      }

    NSEvent* event;
    while ((event = [app nextEventMatchingMask:NSEventMaskAny
                                     untilDate:[NSDate distantPast]
                                        inMode:NSDefaultRunLoopMode
                                       dequeue:YES])) {
printf("--- Обработка события: Тип = %lu\n", (unsigned long)[event type]);
        fflush(stdout);
      auto m_ulView = m_inputHost;
      if (m_ulView) { // Используем m_ulView вместо m_browser_.get()

            ultralight::MouseEvent ulMouseEvent;

            float contentViewHeight = [contentView frame].size.height;
            NSPoint locationInWindow = [event locationInWindow];

            // 2. КОРРЕКТНАЯ ИНВЕРСИЯ Y-ОСИ
            ulMouseEvent.x = static_cast<int>(locationInWindow.x);
            ulMouseEvent.y = static_cast<int>(contentViewHeight - locationInWindow.y);

            switch ([event type]) {
                case NSEventTypeMouseMoved: {
                    ulMouseEvent.type = ultralight::MouseEvent::kType_MouseMoved;
                    m_ulView->FireMouseEvent(ulMouseEvent);
                    break;
                }

                // Специальная обработка для выхода
                case NSEventTypeMouseExited: {
                    // Координаты мыши должны быть теми, где произошло событие,
                    // но Ultralight в основном использует тип события.
                    ulMouseEvent.type = ultralight::MouseEvent::kType_MouseMoved;
                    m_ulView->FireMouseEvent(ulMouseEvent);
                    break;
                }

                // Обычно NSEventTypeMouseEntered обрабатывается как просто MouseMoved
                case NSEventTypeMouseEntered: {
                    ulMouseEvent.type = ultralight::MouseEvent::kType_MouseMoved;
                    m_ulView->FireMouseEvent(ulMouseEvent);
                    break;
                }

                // --- НАЖАТИЕ МЫШИ ---
                case NSEventTypeLeftMouseDown:
                case NSEventTypeRightMouseDown:
                case NSEventTypeOtherMouseDown: {
                    ulMouseEvent.type = ultralight::MouseEvent::kType_MouseDown;

                    if ([event buttonNumber] == 0) { // Левая кнопка
                        ulMouseEvent.button = ultralight::MouseEvent::kButton_Left;
                    } else if ([event buttonNumber] == 1) { // Правая кнопка
                        ulMouseEvent.button = ultralight::MouseEvent::kButton_Right;
                    } else if ([event buttonNumber] == 2) { // Средняя кнопка
                        ulMouseEvent.button = ultralight::MouseEvent::kButton_Middle;
                    }
                    m_ulView->FireMouseEvent(ulMouseEvent);
                    break;
                }

                // --- ОТПУСКАНИЕ МЫШИ ---
                case NSEventTypeLeftMouseUp:
                case NSEventTypeRightMouseUp:
                case NSEventTypeOtherMouseUp: {
                    ulMouseEvent.type = ultralight::MouseEvent::kType_MouseUp;

                    if ([event buttonNumber] == 0) {
                        ulMouseEvent.button = ultralight::MouseEvent::kButton_Left;
                    } else if ([event buttonNumber] == 1) {
                        ulMouseEvent.button = ultralight::MouseEvent::kButton_Right;
                    } else if ([event buttonNumber] == 2) {
                        ulMouseEvent.button = ultralight::MouseEvent::kButton_Middle;
                    }
                    m_ulView->FireMouseEvent(ulMouseEvent);
                    break;
                }

                // --- КОЛЕСО ПРОКРУТКИ ---
                case NSEventTypeScrollWheel: {
                  NSLog(@"[SCROLL] Cocoa Delta X:%.1f, Delta Y:%.1f",
                          [event scrollingDeltaX], [event scrollingDeltaY]);
                        ultralight::ScrollEvent ulScrollEvent;
                        ulScrollEvent.type = ultralight::ScrollEvent::kType_ScrollByPixel;
                        const float SCROLL_SCALE_FACTOR = 10.0f;
                        ulScrollEvent.delta_x = static_cast<int>([event scrollingDeltaX] * -SCROLL_SCALE_FACTOR);
                        ulScrollEvent.delta_y = static_cast<int>([event scrollingDeltaY] * -SCROLL_SCALE_FACTOR);
                        m_ulView->FireScrollEvent(ulScrollEvent);
                    break;

                }


                  // --- НАЖАТИЕ КЛАВИШИ ---
case NSEventTypeKeyDown: {
    ultralight::KeyEvent ulKeyEvent;
    ulKeyEvent.type = ultralight::KeyEvent::kType_RawKeyDown;
    ulKeyEvent.virtual_key_code = [event keyCode];
    ulKeyEvent.native_key_code = [event keyCode];

    // ⭐ КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ: Добавляем флаги модификаторов
    ulKeyEvent.modifiers = getUltralightModifiers([event modifierFlags]);

    m_ulView->FireKeyEvent(ulKeyEvent);

                    NSString* characterString = [event characters]; // Используем [event characters] для символьного ввода

    // ... (Обработка символов) ...

    if (characterString.length > 0) {
        // ...
        ulKeyEvent.type = ultralight::KeyEvent::kType_Char;
        // ...
        // ⭐ КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ: Обновляем модификаторы и для kType_Char
        ulKeyEvent.modifiers = getUltralightModifiers([event modifierFlags]);

        m_ulView->FireKeyEvent(ulKeyEvent);
    }
    break;
}

// --- ОТПУСКАНИЕ КЛАВИШИ ---
case NSEventTypeKeyUp: {
    ultralight::KeyEvent ulKeyEvent;
    ulKeyEvent.type = ultralight::KeyEvent::kType_KeyUp;
    ulKeyEvent.virtual_key_code = [event keyCode];
    ulKeyEvent.native_key_code = [event keyCode];

    // ⭐ КЛЮЧЕВОЕ ИСПРАВЛЕНИЕ: Добавляем флаги модификаторов
    ulKeyEvent.modifiers = getUltralightModifiers([event modifierFlags]);

    m_ulView->FireKeyEvent(ulKeyEvent);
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