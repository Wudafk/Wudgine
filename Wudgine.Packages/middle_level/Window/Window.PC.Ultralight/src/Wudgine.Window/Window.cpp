#include "Wudgine.Window/Window.hpp"
#include <Ultralight/Ultralight.h>
#include <AppCore/AppCore.h>
#include "GLFW/glfw3.h"
#include <iostream>
#include <vector> // Добавлено для работы с std::vector
#include <string>
#include <sstream>

#include "Wudgine.Graphics/components/Viewport.hpp"
#include "Wudgine.Graphics/components/ViewportWebViewTarget.hpp"

using namespace Wudgine::Window;
using namespace ultralight;

// --- Вспомогательные функции GLFW to Ultralight ---

// 1. Преобразование флагов модификаторов
unsigned int Wudgine::Window::Window::getUltralightModifiers(int glfwMods) {
    unsigned int ulFlags = 0;
    if (glfwMods & GLFW_MOD_SHIFT) {
        ulFlags |= KeyEvent::kMod_ShiftKey;
    }
    if (glfwMods & GLFW_MOD_CONTROL) {
        ulFlags |= KeyEvent::kMod_CtrlKey;
    }
    if (glfwMods & GLFW_MOD_ALT) {
        ulFlags |= KeyEvent::kMod_AltKey;
    }
    if (glfwMods & GLFW_MOD_SUPER) { // Command/Windows Key
        ulFlags |= KeyEvent::kMod_MetaKey;
    }
    return ulFlags;
}

// 2. Преобразование кодов клавиш
unsigned int Wudgine::Window::Window::getUltralightKey(int glfwKey) {
    // В большинстве случаев коды клавиш GLFW и Ultralight AppCore::Keys::KeyCodes совпадают.
    return static_cast<unsigned int>(glfwKey);
}

// 3. Получение обязательных расширений Vulkan для GLFW
// Этот метод должен быть объявлен в Window.hpp как public static:
// static std::vector<const char*> GetRequiredVulkanExtensions();
std::vector<const char*> Wudgine::Window::Window::GetRequiredVulkanExtensions() {
    uint32_t extensionCount = 0;
    const char** extensions = glfwGetRequiredInstanceExtensions(&extensionCount);

    if (extensions == nullptr) {
        std::cerr << "ERROR: glfwGetRequiredInstanceExtensions returned NULL. Vulkan support may be missing." << std::endl;
        return {};
    }

    std::vector<const char*> requiredExtensions(extensions, extensions + extensionCount);
    return requiredExtensions;
}


// --- Статические колбэки GLFW ---

void Wudgine::Window::Window::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

    if (self && self->m_focusedView) {
        ScrollEvent ulScrollEvent;
        ulScrollEvent.type = ScrollEvent::kType_ScrollByPixel;

        const float SCROLL_SCALE_FACTOR = 1;//30.0f;
        ulScrollEvent.delta_x = static_cast<int>(xoffset * SCROLL_SCALE_FACTOR);
        // Инвертируем Y для Ultralight
        ulScrollEvent.delta_y = static_cast<int>(yoffset * SCROLL_SCALE_FACTOR);
        // ulScrollEvent.modifiers = getUltralightModifiers(glfwGetKeyMods(window));

        self->m_focusedView->FireScrollEvent(ulScrollEvent);
    }
}

// void Wudgine::Window::Window::mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
//     Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
//
//     if (!self || !self->m_focusedView) {
//         return;
//     }
//
//     double x, y;
//     glfwGetCursorPos(window, &x, &y);
//     int ix = static_cast<int>(x);
//     int iy = static_cast<int>(y);
//
//     // --- ИЗМЕНЕНИЕ ДЛЯ ИМИТАЦИИ CONTEXTMENU ---
//     if (button == GLFW_MOUSE_BUTTON_RIGHT) {
//         if (action == GLFW_PRESS) {
//             // Предотвращаем отправку MouseDown/MouseUp в Ultralight, чтобы предотвратить
//             // нежелательное или неправильное поведение, связанное с правым кликом.
//
//             // Выполняем скрипт, который программно запускает событие contextmenu.
//             std::stringstream ss;
//             ss << "window.dispatchContextMenu(" << ix << ", " << iy << ");";
//
//             std::cout << ss.str() << std::endl;
//
//             self->m_focusedView->EvaluateScript(ultralight::String(ss.str().c_str()));
//         }
//         // ВАЖНО: Возвращаемся, чтобы не генерировать MouseEvent для Ultralight.
//         return;
//     }
//     // ------------------------------------
//
//     // Логика для Left и Middle кнопок остается без изменений:
//     MouseEvent ulMouseEvent;
//     ulMouseEvent.type = (action == GLFW_PRESS) ? MouseEvent::kType_MouseDown : MouseEvent::kType_MouseUp;
//     ulMouseEvent.x = ix;
//     ulMouseEvent.y = iy;
//
//     // ... (остальной код обработки ulMouseEvent)
//
//     // ...
//
//     self->m_focusedView->FireMouseEvent(ulMouseEvent);
// }

void Wudgine::Window::Window::mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!self) return;

    double x, y;
    glfwGetCursorPos(window, &x, &y);

    int lx, ly;
    // 1. Ищем Viewport под курсором в момент клика
    void* targetRawPtr = self->FindViewAtPoint(x, y, lx, ly);
    ultralight::View* targetView = static_cast<ultralight::View*>(targetRawPtr);

    // 2. ОБНОВЛЕНИЕ m_focusedView
    // Это должно происходить при нажатии (PRESS)
    if (action == GLFW_PRESS) {
        // Если мы кликнули по новому вьюпорту, снимаем фокус со старого и даем новому
        if (self->m_focusedView && self->m_focusedView != targetView) {
            self->m_focusedView->Unfocus();
        }

        self->m_focusedView = targetView; // Устанавливаем новый активный вью для клавиатуры

        if (self->m_focusedView) {
            self->m_focusedView->Focus();
        }

        // Логика захвата для Drag & Drop (о которой говорили ранее)
        self->m_capturedView = targetView;
        if (targetView) {
            self->m_captureOriginX = (float)x - (float)lx;
            self->m_captureOriginY = (float)y - (float)ly;
        }
    } else if (action == GLFW_RELEASE) {
        self->m_capturedView = nullptr;
    }

    // 3. ОПРЕДЕЛЕНИЕ ЦЕЛИ СОБЫТИЯ
    // Если мышь захвачена — шлем в захваченное. Если нет — в то, что под мышью.
    ultralight::View* activeView = self->m_capturedView ? self->m_capturedView : targetView;

    if (!activeView) return;

    // Вычисляем координаты для события
    int finalX = self->m_capturedView ? static_cast<int>(x - self->m_captureOriginX) : lx;
    int finalY = self->m_capturedView ? static_cast<int>(y - self->m_captureOriginY) : ly;

    // 4. ОБРАБОТКА CONTEXTMENU
    if (button == GLFW_MOUSE_BUTTON_RIGHT) {
        if (action == GLFW_PRESS) {
            std::stringstream ss;
            ss << "window.dispatchContextMenu(" << finalX << ", " << finalY << ");";
            activeView->EvaluateScript(ultralight::String(ss.str().c_str()));
        }
        return;
    }

    // 5. ОТПРАВКА MouseEvent
    MouseEvent ulMouseEvent;
    ulMouseEvent.type = (action == GLFW_PRESS) ? MouseEvent::kType_MouseDown : MouseEvent::kType_MouseUp;
    ulMouseEvent.x = finalX;
    ulMouseEvent.y = finalY;

    if (button == GLFW_MOUSE_BUTTON_LEFT)
        ulMouseEvent.button = MouseEvent::kButton_Left;
    else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
        ulMouseEvent.button = MouseEvent::kButton_Middle;
    else
        ulMouseEvent.button = MouseEvent::kButton_Right;

    activeView->FireMouseEvent(ulMouseEvent);
}

void Wudgine::Window::Window::UpdateMousePointer() {
    return;
    double xpos, ypos;
    glfwGetCursorPos(m_glfwWindow, &xpos, &ypos);

    cursor_pos_callback(m_glfwWindow, xpos, ypos);
}

// void Wudgine::Window::Window::cursor_pos_callback(GLFWwindow* window, double xpos, double ypos) {
//     Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
//     if (!self) return;
//
//     int lx, ly;
//     // Ищем View и получаем локальные координаты
//     void* targetRawPtr = self->FindViewAtPoint(xpos, ypos, lx, ly);
//
//     if (targetRawPtr) {
//         ultralight::View* targetView = static_cast<ultralight::View*>(targetRawPtr);
//         self->m_focusedView = targetView;
//         targetView->Focus();
//
//         MouseEvent ulMouseEvent;
//         ulMouseEvent.type = MouseEvent::kType_MouseMoved;
//
//         ulMouseEvent.x = lx;//static_cast<int>(xpos);
//         ulMouseEvent.y = ly;//static_cast<int>(ypos);
//
//         // Устанавливаем текущую нажатую кнопку для MouseMoved
//         if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
//             ulMouseEvent.button = MouseEvent::kButton_Left;
//         else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
//             ulMouseEvent.button = MouseEvent::kButton_Right;
//         else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS)
//             ulMouseEvent.button = MouseEvent::kButton_Middle;
//         else
//             ulMouseEvent.button = MouseEvent::kButton_None;
//
//         self->m_focusedView->FireMouseEvent(ulMouseEvent);
//     }
// }

ultralight::MouseEvent::Button Wudgine::Window::Window::getCurrentMouseButton(GLFWwindow* window) {
    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
        return ultralight::MouseEvent::kButton_Left;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
        return ultralight::MouseEvent::kButton_Right;

    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS)
        return ultralight::MouseEvent::kButton_Middle;

    return ultralight::MouseEvent::kButton_None;
}

void Wudgine::Window::Window::cursor_pos_callback(GLFWwindow* window, double xpos, double ypos) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!self) return;

    int lx, ly;
    void* targetRawPtr = self->FindViewAtPoint(xpos, ypos, lx, ly);
    ultralight::View* targetView = static_cast<ultralight::View*>(targetRawPtr);

    // Если мышь захвачена (Drag & Drop), отправляем события только захваченному вью
    if (self->m_capturedView) {
        MouseEvent ev;
        ev.type = MouseEvent::kType_MouseMoved;
        ev.x = static_cast<int>(xpos - self->m_captureOriginX);
        ev.y = static_cast<int>(ypos - self->m_captureOriginY);
        ev.button = self->getCurrentMouseButton(window); // Вспомогательная функция
        self->m_capturedView->FireMouseEvent(ev);
        return;
    }

    // Если мы перешли с одного View на другое, нужно уведомить старое, что мышь ушла
    if (self->m_lastHoveredView && self->m_lastHoveredView != targetView) {
        MouseEvent outEv;
        outEv.type = MouseEvent::kType_MouseMoved;
        outEv.x = -10000; // Координаты за пределами экрана для срабатывания mouseleave
        outEv.y = -10000;
        outEv.button = MouseEvent::kButton_None;
        self->m_lastHoveredView->FireMouseEvent(outEv);
    }
    self->m_lastHoveredView = targetView;

    if (targetView) {
        // УБРАЛИ ПОСТОЯННЫЙ Focus() ОТСЮДА

        MouseEvent ulMouseEvent;
        ulMouseEvent.type = MouseEvent::kType_MouseMoved;
        ulMouseEvent.x = lx;
        ulMouseEvent.y = ly;

        // Определяем кнопку
        if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS)
            ulMouseEvent.button = MouseEvent::kButton_Left;
        else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS)
            ulMouseEvent.button = MouseEvent::kButton_Right;
        else if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS)
            ulMouseEvent.button = MouseEvent::kButton_Middle;
        else
            ulMouseEvent.button = MouseEvent::kButton_None;

        targetView->FireMouseEvent(ulMouseEvent);
    }
}

void Wudgine::Window::Window::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

    if (self && self->m_focusedView) {
        KeyEvent ulKeyEvent;
        ulKeyEvent.virtual_key_code = getUltralightKey(key);
        ulKeyEvent.native_key_code = scancode;
        ulKeyEvent.modifiers = getUltralightModifiers(mods);

        // RawKeyDown/KeyUp
        if (action == GLFW_PRESS || action == GLFW_REPEAT) {
            ulKeyEvent.type = KeyEvent::kType_RawKeyDown;
            self->m_focusedView->FireKeyEvent(ulKeyEvent);
        } else if (action == GLFW_RELEASE) {
            ulKeyEvent.type = KeyEvent::kType_KeyUp;
            self->m_focusedView->FireKeyEvent(ulKeyEvent);
        }
    }
}

void Wudgine::Window::Window::character_callback(GLFWwindow* window, unsigned int codepoint) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

    if (self && self->m_focusedView) {
        KeyEvent ulKeyEvent;
        ulKeyEvent.type = KeyEvent::kType_Char;
        // Модификаторы для символьного ввода
        // ulKeyEvent.modifiers = getUltralightModifiers(glfwGetKeyMods(window));

        // Преобразование codepoint в строку UTF-8
        char text_buf[5] = {0};
        int len = 0;
        if (codepoint <= 0x7F) {
            text_buf[0] = static_cast<char>(codepoint);
            len = 1;
        } else if (codepoint <= 0x7FF) {
            text_buf[0] = static_cast<char>(0xC0 | ((codepoint >> 6) & 0x1F));
            text_buf[1] = static_cast<char>(0x80 | (codepoint & 0x3F));
            len = 2;
        } else if (codepoint <= 0xFFFF) {
            text_buf[0] = static_cast<char>(0xE0 | ((codepoint >> 12) & 0x0F));
            text_buf[1] = static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
            text_buf[2] = static_cast<char>(0x80 | (codepoint & 0x3F));
            len = 3;
        } else if (codepoint <= 0x10FFFF) {
            text_buf[0] = static_cast<char>(0xF0 | ((codepoint >> 18) & 0x07));
            text_buf[1] = static_cast<char>(0x80 | ((codepoint >> 12) & 0x3F));
            text_buf[2] = static_cast<char>(0x80 | ((codepoint >> 6) & 0x3F));
            text_buf[3] = static_cast<char>(0x80 | (codepoint & 0x3F));
            len = 4;
        }

        ulKeyEvent.text = String(text_buf, len);
        ulKeyEvent.unmodified_text = ulKeyEvent.text;

        self->m_focusedView->FireKeyEvent(ulKeyEvent);
    }
}

void Wudgine::Window::Window::focus_callback(GLFWwindow* window, int focused) {
    Window* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

    if (self) {
        self->SetFocus(focused == GLFW_TRUE);
    }
}


// --- Реализация методов iWindow ---

Wudgine::Window::Window::Window(int width, int height, const char* title) {
    // 1. Инициализация GLFW (обычно делается один раз в main, но здесь для самодостаточности)
    if (!glfwInit()) {
        std::cerr << "ERROR: Failed to initialize GLFW" << std::endl;
        return; // Или throw
    }

    // 2. Настройка Vulkan-совместимого окна
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
    glfwWindowHint(GLFW_MAXIMIZED, GL_FALSE);

    // ************ ДОБАВЛЕНА ПРОВЕРКА ПОДДЕРЖКИ VULKAN ************
    if (!glfwVulkanSupported()) {
        std::cerr << "ERROR: GLFW reports Vulkan is not supported on this system." << std::endl;
        // Продолжаем, но без возможности использования Vulkan
    }
    // *************************************************************

    // 3. Создание окна GLFW
    m_glfwWindow = glfwCreateWindow(width, height, title, nullptr, nullptr);

    if (!m_glfwWindow) {
        // Здесь мы не вызываем glfwTerminate, так как это должен делать деструктор/приложение
        std::cerr << "ERROR: Failed to create GLFW window" << std::endl;
        return; // Или throw
    }

    // 4. Сохранение указателя на этот C++ объект Window в GLFW
    glfwSetWindowUserPointer(m_glfwWindow, this);

    // 5. Установка колбэков ввода
    glfwSetScrollCallback(m_glfwWindow, scroll_callback);
    glfwSetMouseButtonCallback(m_glfwWindow, mouse_button_callback);
    glfwSetCursorPosCallback(m_glfwWindow, cursor_pos_callback);
    glfwSetKeyCallback(m_glfwWindow, key_callback);
    glfwSetCharCallback(m_glfwWindow, character_callback);
    glfwSetWindowFocusCallback(m_glfwWindow, focus_callback);
}

Wudgine::Window::Window::~Window() {
    if (m_glfwWindow) {
        glfwDestroyWindow(m_glfwWindow);
    }
    // Вызываем glfwTerminate(), так как glfwInit() был вызван в конструкторе.
    // Это безопасно, если у нас нет других активных GLFW-окон.
    glfwTerminate();
}

void Wudgine::Window::Window::Show() {
    if (m_glfwWindow) {
        glfwShowWindow(m_glfwWindow);
    }
}

void Wudgine::Window::Window::Hide() {
    if (m_glfwWindow) {
        glfwHideWindow(m_glfwWindow);
    }
}

double lastTime = 0.0;
int frameCount = 0;

void showFPS(GLFWwindow *pWindow) {
    double currentTime = glfwGetTime();
    double delta = currentTime - lastTime;
    frameCount++;

    if (delta >= 1.0) { // Update FPS every second
        double fps = static_cast<double>(frameCount) / delta;
        std::stringstream ss;
        ss << "My Application [" << static_cast<int>(fps) << " FPS]";
        glfwSetWindowTitle(pWindow, ss.str().c_str());

        frameCount = 0;
        lastTime = currentTime;
    }
}


void Wudgine::Window::Window::PollEvents() {
    if (m_glfwWindow) {
        glfwPollEvents();

        UpdateMousePointer();

        showFPS(m_glfwWindow);
    }
}

bool Wudgine::Window::Window::ShouldClose() {
    if (m_glfwWindow) {
        return glfwWindowShouldClose(m_glfwWindow);
    }
    return true;
}

void* Wudgine::Window::Window::GetNativeHandle() {
    // Для Vulkan-интеграции Wudgine, скорее всего, потребуется сам GLFWwindow*.
    // Однако, для Vulkan-Surface лучше использовать glfwCreateWindowSurface.
    return static_cast<void*>(m_glfwWindow);
}

// *** РЕАЛИЗАЦИЯ ФУНКЦИИ ДЛЯ СОЗДАНИЯ VULKAN-ПОВЕРХНОСТИ ***
/**
 * @brief Создает поверхность Vulkan (VkSurfaceKHR) для окна GLFW.
 * @param instance Экземпляр VkInstance.
 * @param allocator Указатель на VkAllocationCallbacks (может быть nullptr).
 * @param surface Указатель на VkSurfaceKHR, куда будет записан созданный объект поверхности.
 * @return VkResult Результат операции Vulkan.
 */
VkResult Wudgine::Window::Window::CreateVulkanSurface(
    VkInstance instance,
    const VkAllocationCallbacks* allocator,
    VkSurfaceKHR* surface)
{
    if (!m_glfwWindow) {
        std::cerr << "ERROR: Cannot create Vulkan surface: GLFW window is not initialized." << std::endl;
        // Возвращаем соответствующий код ошибки Vulkan
        return VK_ERROR_INITIALIZATION_FAILED;
    }

    // GLFW предоставляет функцию-обертку (glfwCreateWindowSurface), которая
    // использует нативные API (Win32, Xlib, Cocoa) для создания VkSurfaceKHR.
    return glfwCreateWindowSurface(instance, m_glfwWindow, allocator, surface);
}

void Wudgine::Window::Window::SetFocus(bool focused) {
    if (m_focusedView) {
        if (focused) {
            m_focusedView->Focus();
        } else {
            m_focusedView->Unfocus();
        }
    }
}


int Wudgine::Window::Window::GetWidth() {
    int width;
    int height;
    glfwGetFramebufferSize(m_glfwWindow, &width, &height);
    return width;
}

int Wudgine::Window::Window::GetHeight() {
    int width;
    int height;
    glfwGetFramebufferSize(m_glfwWindow, &width, &height);
    return height;
}

float Wudgine::Window::Window::getSystemDisplayScale() {
    float xscale, yscale;
    glfwGetWindowContentScale(m_glfwWindow, &xscale, &yscale);
    return xscale; // На Mac xscale и yscale обычно одинаковы (например, 2.0)
}

void* Wudgine::Window::Window::FindViewAtPoint(double xpos, double ypos, int& localX, int& localY) {
    if (!m_entityManager) return nullptr;

    int windowW, windowH;
    glfwGetWindowSize(m_glfwWindow, &windowW, &windowH);

    void* bestMatch = nullptr;
    int highestZ = -1000000;

    if (!m_systemManager) return nullptr;

    auto webViewSystem = m_systemManager->getSystem<Graphics::WebViewSystem>();
    if (!webViewSystem) return nullptr;

    for (auto entity : m_viewportEntities) {
        // Предположим, у вас есть компоненты Viewport и указатель на ultralight::View
        if (!m_entityManager->hasComponent<Graphics::Viewport>(entity)) continue;
        if (!m_entityManager->hasComponent<Graphics::ViewportWebViewTarget>(entity)) continue;
        auto viewport = m_entityManager->getComponent<Graphics::Viewport>(entity);
        auto viewportWebViewTarget = m_entityManager->getComponent<Graphics::ViewportWebViewTarget>(entity);

        auto webViewImpl = webViewSystem->GetImpl(viewportWebViewTarget.targetEntity, m_entityManager);
        auto view = webViewImpl->GetView();

        // Считаем абсолютные координаты из относительных (0.0 - 1.0)
        int absX = static_cast<int>(viewport.x * windowW);
        int absY = static_cast<int>(viewport.y * windowH);
        int absW = static_cast<int>(viewport.width * windowW);
        int absH = static_cast<int>(viewport.height * windowH);

        // Проверка попадания
        if (xpos >= absX && xpos < (absX + absW) && ypos >= absY && ypos < (absY + absH)) {
            // Учитываем zIndex для перекрывающихся WebView
            if (viewport.zIndex > highestZ) {
                highestZ = viewport.zIndex;
                bestMatch = static_cast<void*>(view.get());
                // bestMatch = view;
                localX = static_cast<int>(xpos - absX);
                localY = static_cast<int>(ypos - absY);
            }
        }
    }
    return bestMatch;
}