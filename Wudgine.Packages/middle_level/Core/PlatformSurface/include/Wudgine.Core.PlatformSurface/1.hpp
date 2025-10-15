#include <webgpu/webgpu.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <map>

// Включаем заголовки SDL/Emscripten
#ifdef __EMSCRIPTEN__
    #include <emscripten/html5.h>
#else
    // В SDL3 это по-прежнему основные заголовки
    #include <SDL.h>
    #include <SDL_syswm.h>
#endif

// =========================================================
// 1. АБСТРАКЦИЯ ПОВЕРХНОСТИ И ОКНА (IPlatformSurfaceCore)
// =========================================================

/**
 * @brief Абстрактный интерфейс для управления окном и поверхностью (ядро).
 * * Предоставляет методы, которые нужны рендереру для инициализации.
 */
class IPlatformSurfaceCore {
public:
    virtual ~IPlatformSurfaceCore() = default;

    /** @brief Создает окно/Canvas. */
    virtual bool Init(int width, int height, const std::string& title) = 0;

    /** @brief Очистка ресурсов. */
    virtual void Cleanup() = 0;

    /** @brief Получает нативный указатель на окно (для WGPU/Vulkan). */
    virtual void* GetNativeWindow() const = 0;

    /** @brief Обработка событий платформы (например, SDL). */
    virtual bool HandleEvents() = 0;

    /** @brief Получает размеры окна. */
    virtual void GetSize(int& width, int& height) const = 0;

    /** @brief Проверка, должен ли цикл приложения продолжаться. */
    virtual bool IsRunning() const = 0;
};

// =========================================================
// 1.1 КОНКРЕТНАЯ РЕАЛИЗАЦИЯ ПОВЕРХНОСТИ ДЛЯ SDL (Обновлено до SDL3)
// =========================================================

class SDLPlatformSurfaceCore : public IPlatformSurfaceCore {
private:
    #ifndef __EMSCRIPTEN__
    SDL_Window* m_window = nullptr;
    bool m_isRunning = true;
    #endif

public:
    // Деструктор (для нативных)
    ~SDLPlatformSurfaceCore() override { Cleanup(); }

    bool Init(int width, int height, const std::string& title) override {
        #ifdef __EMSCRIPTEN__
            // В Web-билде Emscripten/SDL создаст Canvas автоматически.
            std::cout << "Платформа: Web/Emscripten. Canvas будет создан автоматически." << std::endl;
            return true;
        #else
            // Нативная инициализация SDL
            if (SDL_Init(SDL_INIT_VIDEO) < 0) {
                std::cerr << "Не удалось инициализировать SDL: " << SDL_GetError() << std::endl;
                return false;
            }

            // SDL3: SDL_CreateWindow больше не принимает аргументы позиции (x, y).
            // Центрирование происходит по умолчанию или через флаги.
            m_window = SDL_CreateWindow(
                title.c_str(),
                width, height,
                // Флаги SDL3
                SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
            );

            if (!m_window) {
                std::cerr << "Не удалось создать окно SDL: " << SDL_GetError() << std::endl;
                SDL_Quit();
                return false;
            }
            std::cout << "Платформа: Нативная (SDL3). Окно создано." << std::endl;
            return true;
        #endif
    }

    void Cleanup() override {
        #ifndef __EMSCRIPTEN__
            if (m_window) {
                SDL_DestroyWindow(m_window);
            }
            SDL_Quit();
        #endif
    }

    void* GetNativeWindow() const override {
        #ifdef __EMSCRIPTEN__
            // В Web-билде возвращаем nullptr, т.к. WebGPU Surface не требует SDL_Window*
            return nullptr;
        #else
            // SDL3: SDL_GetProperty(SDL_PROP_WINDOW_VULKAN_SURFACE_HANDLE)
            // или SDL_GetWindowWMInfo для получения нативного дескриптора.
            return m_window;
        #endif
    }

    void GetSize(int& width, int& height) const override {
        #ifdef __EMSCRIPTEN__
            // В Web-билде используем размеры Canvas, заданные в main loop
            width = 800;
            height = 600;
        #else
            if (m_window) {
                // SDL3: Для рендеринга (Swap Chain) необходим размер в пикселях.
                // SDL_GetWindowSize возвращает размер в координатах (points).
                // Используем SDL_GetWindowSizeInPixels.
                SDL_GetWindowSizeInPixels(m_window, &width, &height);
            } else {
                width = 0; height = 0;
            }
        #endif
    }

    bool HandleEvents() override {
        #ifdef __EMSCRIPTEN__
            // События обрабатываются автоматически в главном цикле Emscripten
            return true;
        #else
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                // SDL3: Событие выхода изменило константу на SDL_EVENT_QUIT
                if (event.type == SDL_EVENT_QUIT) {
                    m_isRunning = false;
                }
                // TODO: Добавить обработку изменения размера окна (SDL_EVENT_WINDOW_RESIZED)
            }
            return m_isRunning;
        #endif
    }

    bool IsRunning() const override {
        #ifdef __EMSCRIPTEN__
            // В Web-билде всегда "работает" пока не закроется вкладка
            return true;
        #else
            return m_isRunning;
        #endif
    }
};

// =========================================================
// 1.2 ФАБРИКА ПЛАТФОРМЕННЫХ ПОВЕРХНОСТЕЙ
// =========================================================

/**
 * @brief Фабричная функция для создания конкретной реализации IPlatformSurfaceCore.
 */
std::unique_ptr<IPlatformSurfaceCore> CreatePlatformSurface() {
    return std::make_unique<SDLPlatformSurfaceCore>();
}

// =========================================================
// 2. АБСТРАКЦИЯ РЕНДЕР-БЭКЕНДА (IRenderBackendCore)
// =========================================================

/**
 * @brief Абстрактный интерфейс для конкретной реализации графического API (WebGPU, Vulkan, ...).
 */
class IRenderBackendCore {
public:
    virtual ~IRenderBackendCore() = default;

    /** * @brief Инициализация API. */
    virtual bool Init(IPlatformSurfaceCore* surface, int preferredApiHint) = 0;

    /** @brief Выполнение команд отрисовки. */
    virtual void Render() = 0;

    /** @brief Очистка ресурсов API. */
    virtual void Cleanup() = 0;

    // В реальном коде здесь были бы методы для создания буферов, текстур, пайплайнов.
};

// =========================================================
// 2.1 КОНКРЕТНАЯ РЕАЛИЗАЦИЯ БЭКЕНДА ДЛЯ WebGPU (WebGPU_RenderBackendCore)
// =========================================================

class WebGPU_RenderBackendCore : public IRenderBackendCore {
private:
    wgpu::Instance m_instance = nullptr;
    wgpu::Device m_device = nullptr;
    wgpu::Queue m_queue = nullptr;
    wgpu::SwapChain m_swapChain = nullptr;
    wgpu::TextureFormat m_swapChainFormat = wgpu::TextureFormat::BGRA8Unorm;
    IPlatformSurfaceCore* m_surface = nullptr;

    /** @brief Вспомогательная функция для создания wgpu::Surface. */
    wgpu::Surface createWgpuSurface() {
        wgpu::SurfaceDescriptor surfaceDesc{};

        #ifdef __EMSCRIPTEN__
            // --- WEB BROWSER / EMSCRIPTEN ---
            wgpu::SurfaceDescriptorFromCanvasHTMLSelector canvasDesc{};
            canvasDesc.selector = "#canvas";
            surfaceDesc.nextInChain = &canvasDesc;

        #else
            // --- NATIVE / SDL PLATFORMS ---
            // SDL3: Использование SDL_GetWindowWMInfo и SDL_SysWMinfo остается похожим
            // для извлечения нативных дескрипторов (HWND, Display, итд) для WGPU.
            SDL_Window* sdlWindow = static_cast<SDL_Window*>(m_surface->GetNativeWindow());

            SDL_SysWMinfo wmInfo;
            SDL_VERSION(&wmInfo.version); // Устанавливаем версию SDL3

            if (!SDL_GetWindowWMInfo(sdlWindow, &wmInfo)) {
                std::cerr << "WGPU: Не удалось получить WM info SDL: " << SDL_GetError() << std::endl;
                return nullptr;
            }

            #if defined(_WIN32)
                wgpu::SurfaceDescriptorFromWindowsHWND chain{};
                chain.hwnd = wmInfo.info.win.hwnd;
                chain.hinstance = wmInfo.info.win.hinstance;
                surfaceDesc.nextInChain = &chain;
            #elif defined(__linux__) && defined(SDL_VIDEO_DRIVER_X11)
                wgpu::SurfaceDescriptorFromXlibWindow chain{};
                chain.display = wmInfo.info.x11.display;
                chain.window = wmInfo.info.x11.window;
                surfaceDesc.nextInChain = &chain;
            #elif defined(__APPLE__) // macOS/iOS
                // TODO: Реализация для Metal
                std::cerr << "WGPU: Metal-реализация Surface не добавлена." << std::endl;
                return nullptr;
            #else
                std::cerr << "WGPU: Неподдерживаемая нативная платформа SDL." << std::endl;
                return nullptr;
            #endif

        #endif // __EMSCRIPTEN__

        return m_instance.CreateSurface(&surfaceDesc);
    }

    /** @brief Создание SwapChain. */
    bool createSwapChain(const wgpu::Surface& surface) {
        // Получаем размеры окна из абстракции поверхности
        int width, height;
        m_surface->GetSize(width, height);

        if (width == 0 || height == 0) {
            std::cerr << "WGPU: Неверные размеры окна для SwapChain." << std::endl;
            return false;
        }

        wgpu::SwapChainDescriptor swapChainDesc{};
        swapChainDesc.usage = wgpu::TextureUsage::RenderAttachment;
        swapChainDesc.format = m_swapChainFormat;
        swapChainDesc.width = static_cast<uint32_t>(width);
        swapChainDesc.height = static_cast<uint32_t>(height);
        swapChainDesc.presentMode = wgpu::PresentMode::Fifo;

        m_swapChain = m_device.CreateSwapChain(surface, &swapChainDesc);

        return m_swapChain != nullptr;
    }

public:
    ~WebGPU_RenderBackendCore() override { Cleanup(); }

    bool Init(IPlatformSurfaceCore* surface, int preferredApiHint) override {
        m_surface = surface;
        std::cout << "--- Инициализация WebGPU Render Backend Core ---" << std::endl;

        wgpu::InstanceDescriptor instanceDesc{};
        m_instance = wgpu::CreateInstance(&instanceDesc);
        if (!m_instance) {
            std::cerr << "WGPU: Не удалось создать Instance." << std::endl;
            return false;
        }

        wgpu::Surface wgpuSurface = createWgpuSurface();
        if (!wgpuSurface) {
            std::cerr << "WGPU: Не удалось создать Surface." << std::endl;
            return false;
        }

        wgpu::RequestAdapterOptions adapterOpts{};
        adapterOpts.compatibleSurface = wgpuSurface;

        #ifndef __EMSCRIPTEN__
            wgpu::BackendType backend = static_cast<wgpu::BackendType>(preferredApiHint);
            adapterOpts.backendType = backend;
        #endif

        wgpu::Adapter adapter = m_instance.RequestAdapter(adapterOpts);
        if (!adapter) {
            std::cerr << "WGPU: Не удалось получить Adapter!" << std::endl;
            return false;
        }

        wgpu::DeviceDescriptor deviceDesc{};
        m_device = adapter.RequestDevice(deviceDesc);

        if (!m_device) {
            std::cerr << "WGPU: Не удалось получить Device!" << std::endl;
            return false;
        }

        if (!createSwapChain(wgpuSurface)) {
             std::cerr << "WGPU: Не удалось создать SwapChain!" << std::endl;
             return false;
        }

        m_queue = m_device.GetQueue();
        std::cout << "WGPU: Инициализация WebGPU завершена успешно." << std::endl;
        return true;
    }

    void Render() override {
        if (!m_device || !m_queue || !m_swapChain) return;

        wgpu::TextureView nextTexture = m_swapChain.GetCurrentTextureView();
        if (!nextTexture) {
            std::cerr << "WGPU: Не удалось получить следующую текстуру SwapChain!" << std::endl;
            return;
        }

        wgpu::CommandEncoderDescriptor commandEncoderDesc{};
        wgpu::CommandEncoder encoder = m_device.CreateCommandEncoder(&commandEncoderDesc);

        wgpu::RenderPassColorAttachment renderPassColorAttachment{};
        renderPassColorAttachment.view = nextTexture;
        renderPassColorAttachment.loadOp = wgpu::LoadOp::Clear;
        renderPassColorAttachment.storeOp = wgpu::StoreOp::Store;
        renderPassColorAttachment.clearValue = {0.0f, 0.0f, 0.4f, 1.0f};

        wgpu::RenderPassDescriptor renderPassDesc{};
        renderPassDesc.colorAttachmentCount = 1;
        renderPassDesc.colorAttachments = &renderPassColorAttachment;

        wgpu::RenderPassEncoder renderPass = encoder.BeginRenderPass(&renderPassDesc);
        renderPass.End();

        wgpu::CommandBufferDescriptor cmdBufferDesc{};
        wgpu::CommandBuffer command = encoder.Finish(&cmdBufferDesc);
        m_queue.Submit(1, &command);

        m_swapChain.Present();
    }

    void Cleanup() override {
        // Очистка WGPU
    }
};

// =========================================================
// 2.2 ЗАГЛУШКА ДЛЯ РЕНДЕРА VULKAN (Vulkan_RenderBackendCore)
// =========================================================

/**
 * @brief Класс-заглушка для демонстрации абстракции Vulkan API.
 */
class Vulkan_RenderBackendCore : public IRenderBackendCore {
public:
    ~Vulkan_RenderBackendCore() override { Cleanup(); }

    bool Init(IPlatformSurfaceCore* surface, int preferredApiHint) override {
        std::cout << "--- Инициализация VULKAN Render Backend Core (Заглушка) ---" << std::endl;

        void* nativeWindow = surface->GetNativeWindow();
        if (nativeWindow) {
            std::cout << "Vulkan: Получен нативный указатель окна (SDL_Window*): " << nativeWindow << std::endl;
        } else {
            std::cout << "Vulkan: Нативный указатель окна не требуется (Web-сборка) или не найден." << std::endl;
        }

        std::cout << "Vulkan: Заглушка успешно инициализирована." << std::endl;
        return true;
    }

    void Render() override {
        // Здесь должна быть логика vkQueueSubmit и vkQueuePresentKHR
        std::cout << "Vulkan: Выполняется заглушечная отрисовка (синий clear color)..." << std::endl;
    }

    void Cleanup() override {
        // Логика очистки Vulkan
    }
};

// =========================================================
// 3. АБСТРАКЦИЯ ВЫСОКОУРОВНЕВЫХ СИСТЕМ (2D/3D)
// =========================================================

/**
 * @brief Заглушка интерфейса, представляющего требования Ultralight GPUDriver.
 * * Эти методы относятся к 2D-отрисовке UI и являются внешним контрактом.
 */
class IUltralightGPUDriver {
public:
    virtual ~IUltralightGPUDriver() = default;
    virtual void BeginDrawing() = 0;
    virtual void DrawGeometry(int vertexCount, int indexCount) = 0;
    virtual void EndDrawing() = 0;
};

/**
 * @brief Адаптер: Реализует IUltralightGPUDriver, используя IRenderBackendCore.
 * * Это мост между 2D-библиотекой (Ultralight) и низкоуровневым API (Vulkan/WebGPU).
 */
class RenderBackendAdapter : public IUltralightGPUDriver {
private:
    IRenderBackendCore* m_backend;
public:
    RenderBackendAdapter(IRenderBackendCore* backend) : m_backend(backend) {
        std::cout << "2D System: Адаптер Ultralight создан, связан с IRenderBackendCore." << std::endl;
    }

    void BeginDrawing() override {
        std::cout << "2D System: BeginDrawing (Подготовка к 2D-отрисовке поверх 3D-сцены)" << std::endl;
    }

    void DrawGeometry(int vertexCount, int indexCount) override {
        std::cout << "2D System: DrawGeometry (Отрисовка 2D-элемента с " << vertexCount << " вершинами через GPU API)." << std::endl;
    }

    void EndDrawing() override {
        std::cout << "2D System: EndDrawing (Завершение 2D-отрисовки)" << std::endl;
    }
};


/**
 * @brief Главный класс рендеринга, который оркестрирует 3D-сцену и 2D-UI.
 * * Этот класс владеет IRenderBackendCore и управляет порядком отрисовки.
 */
class EngineRenderer {
private:
    std::unique_ptr<IRenderBackendCore> m_backend;
    // Используем Адаптер для 2D-системы
    std::unique_ptr<RenderBackendAdapter> m_ultralightDriver;

public:
    EngineRenderer(RendererType type) {
        if (type == RendererType::WebGPU) {
            m_backend = std::make_unique<WebGPU_RenderBackendCore>();
        } else if (type == RendererType::Vulkan) {
            m_backend = std::make_unique<Vulkan_RenderBackendCore>();
        } else {
            std::cerr << "EngineRenderer: Неизвестный тип рендерера." << std::endl;
        }

        if (m_backend) {
            // Создаем 2D-драйвер (Адаптер), который использует наш 3D-бэкенд
            m_ultralightDriver = std::make_unique<RenderBackendAdapter>(m_backend.get());
        }
    }

    bool Init(IPlatformSurfaceCore* surface, int preferredApiHint) {
        if (!m_backend) return false;
        return m_backend->Init(surface, preferredApiHint);
    }

    /**
     * @brief Основная функция отрисовки кадра, управляющая 3D и 2D.
     */
    void RenderFrame() {
        if (!m_backend) return;

        std::cout << "--- ENGINE RENDER START ---" << std::endl;

        // 1. 3D РЕНДЕР (Отрисовка сцены и камеры)
        std::cout << "3D System: Отрисовка геометрии сцены и камеры..." << std::endl;

        // 2. 2D РЕНДЕР (Отрисовка UI/Ultralight)
        m_ultralightDriver->BeginDrawing();
        m_ultralightDriver->DrawGeometry(100, 50); // Имитация отрисовки UI
        m_ultralightDriver->EndDrawing();

        // 3. КОНЕЦ КАДРА (Вызов низкоуровневого бэкенда для выполнения команд и Present)
        m_backend->Render(); // WebGPU/Vulkan выполняет Submit/Present
        std::cout << "--- ENGINE RENDER END ---" << std::endl;
    }

    void Cleanup() {
        if (m_backend) m_backend->Cleanup();
    }
};

// =========================================================
// 4. ГЛАВНЫЙ ЦИКЛ ПРИЛОЖЕНИЯ (МАНИПУЛЯЦИИ ТОЛЬКО ЧЕРЕЗ EngineRenderer)
// =========================================================

enum class RendererType {
    WebGPU,
    Vulkan
};

// Глобальное состояние для цикла Emscripten
struct EngineState {
    std::unique_ptr<IPlatformSurfaceCore> surface;
    std::unique_ptr<EngineRenderer> renderer; // Используем EngineRenderer
};

EngineState g_engineState;

// Функция цикла для Emscripten (Web)
void emscriptenLoop(void* userData) {
    g_engineState.renderer->RenderFrame();
}

// Главная функция (точка входа)
int main(int argc, char* argv[]) {
    // 1. ВЫБОР РЕНДЕРЕРА (Оставлено Vulkan)
    RendererType selectedRenderer = RendererType::Vulkan;

    // 2. СОЗДАНИЕ АБСТРАКЦИЙ
    g_engineState.surface = CreatePlatformSurface();
    // EngineRenderer создает внутри себя IRenderBackendCore и RenderBackendAdapter
    g_engineState.renderer = std::make_unique<EngineRenderer>(selectedRenderer);

    // 3. ИНИЦИАЛИЗАЦИЯ ПОВЕРХНОСТИ
    if (!g_engineState.surface->Init(800, 600, "Abstract Engine Demo (SDL3)")) {
        std::cerr << "Ошибка: Не удалось инициализировать поверхность." << std::endl;
        return 1;
    }

    // 4. ИНИЦИАЛИЗАЦИЯ РЕНДЕРЕРА
    int preferredBackendHint = 0; // Для Vulkan заглушки

    if (!g_engineState.renderer->Init(g_engineState.surface.get(), preferredBackendHint)) {
        std::cerr << "Ошибка: Не удалось инициализировать рендерер." << std::endl;
        return 1;
    }

    // 5. ЗАПУСК ГЛАВНОГО ЦИКЛА
    #ifdef __EMSCRIPTEN__
        // --- WEB LOOP ---
        emscripten_set_main_loop_arg(emscriptenLoop, nullptr, 0, 1);
        return 0;
    #else
        // --- NATIVE LOOP ---
        std::cout << "--- Запуск нативного цикла ---" << std::endl;
        while (g_engineState.surface->IsRunning()) {
            if (!g_engineState.surface->HandleEvents()) {
                break;
            }
            g_engineState.renderer->RenderFrame(); // Вызываем главный рендерер
        }

        // 6. ОЧИСТКА
        g_engineState.renderer->Cleanup();
        g_engineState.surface->Cleanup();
        std::cout << "Приложение завершено." << std::endl;
        return 0;
    #endif
}
