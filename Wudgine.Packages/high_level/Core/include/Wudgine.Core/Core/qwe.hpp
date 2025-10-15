#include <webgpu/webgpu.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <map>

// Включаем заголовки SDL/Emscripten
#ifdef __EMSCRIPTEN__
    #include <emscripten/html5.h>
#else
    #include <SDL.h>
    #include <SDL_syswm.h>
#endif

// =========================================================
// 1. АБСТРАКЦИЯ ПОВЕРХНОСТИ И ОКНА (IPlatformSurface)
// =========================================================

/**
 * @brief Абстрактный интерфейс для управления окном и поверхностью.
 * * Предоставляет методы, которые нужны рендереру для инициализации.
 */
class IPlatformSurface {
public:
    virtual ~IPlatformSurface() = default;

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
// 1.1 КОНКРЕТНАЯ РЕАЛИЗАЦИЯ ПОВЕРХНОСТИ ДЛЯ SDL
// =========================================================

class SDLPlatformSurface : public IPlatformSurface {
private:
    #ifndef __EMSCRIPTEN__
    SDL_Window* m_window = nullptr;
    bool m_isRunning = true;
    #endif

public:
    // Деструктор (для нативных)
    ~SDLPlatformSurface() override { Cleanup(); }

    bool Init(int width, int height, const std::string& title) override {
        #ifdef __EMSCRIPTEN__
            // В Web-билде Emscripten/SDL создаст Canvas автоматически.
            std::cout << "Платформа: Web/Emscripten. Canvas будет создан автоматически." << std::endl;
            // Установка SDL не требуется, но для кросс-совместимости можно сделать:
            return true;
        #else
            // Нативная инициализация SDL
            if (SDL_Init(SDL_INIT_VIDEO) < 0) {
                std::cerr << "Не удалось инициализировать SDL: " << SDL_GetError() << std::endl;
                return false;
            }

            m_window = SDL_CreateWindow(
                title.c_str(),
                SDL_WINDOWPOS_CENTERED,
                SDL_WINDOWPOS_CENTERED,
                width, height,
                SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI
            );

            if (!m_window) {
                std::cerr << "Не удалось создать окно SDL: " << SDL_GetError() << std::endl;
                SDL_Quit();
                return false;
            }
            std::cout << "Платформа: Нативная (SDL). Окно создано." << std::endl;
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
            return m_window;
        #endif
    }

    void GetSize(int& width, int& height) const override {
        #ifdef __EMSCRIPTEN__
            // В Web-билде используем размеры Canvas, заданные в main loop
            // Здесь для примера используем жестко заданные размеры:
            width = 800;
            height = 600;
        #else
            if (m_window) {
                SDL_GetWindowSize(m_window, &width, &height);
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
                if (event.type == SDL_QUIT) {
                    m_isRunning = false;
                }
                // TODO: Добавить обработку изменения размера окна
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
 * @brief Фабричная функция для создания конкретной реализации IPlatformSurface.
 * * Позволяет main() не зависеть от конкретного класса SDLPlatformSurface.
 */
std::unique_ptr<IPlatformSurface> CreatePlatformSurface() {
    // В текущей архитектуре SDLPlatformSurface поддерживает как Web, так и натив.
    // Если бы были другие реализации (например, Qt), выбор бы происходил здесь
    // или через более сложный механизм регистрации.
    return std::make_unique<SDLPlatformSurface>();
}

// =========================================================
// 2. АБСТРАКЦИЯ РЕНДЕРИНГА (IRenderer)
// =========================================================

/**
 * @brief Абстрактный интерфейс для графического рендерера (WebGPU, Vulkan, ...).
 */
class IRenderer {
public:
    virtual ~IRenderer() = default;

    /** * @brief Инициализация рендерера.
     * @param preferredApiHint Общий целочисленный параметр для передачи предпочтений
     * (например, wgpu::BackendType::Vulkan для WebGPU), избегая зависимости от конкретных типов.
     */
    virtual bool Init(IPlatformSurface* surface, int preferredApiHint) = 0;

    /** @brief Выполнение команд отрисовки. */
    virtual void Render() = 0;

    /** @brief Очистка ресурсов рендерера. */
    virtual void Cleanup() = 0;
};

// =========================================================
// 2.1 КОНКРЕТНАЯ РЕАЛИЗАЦИЯ РЕНДЕРА ДЛЯ WebGPU
// =========================================================

class WebGPU_Renderer : public IRenderer {
private:
    wgpu::Instance m_instance = nullptr;
    wgpu::Device m_device = nullptr;
    wgpu::Queue m_queue = nullptr;
    wgpu::SwapChain m_swapChain = nullptr;
    wgpu::TextureFormat m_swapChainFormat = wgpu::TextureFormat::BGRA8Unorm;
    IPlatformSurface* m_surface = nullptr;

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
            SDL_Window* sdlWindow = static_cast<SDL_Window*>(m_surface->GetNativeWindow());

            SDL_SysWMinfo wmInfo;
            SDL_VERSION(&wmInfo.version);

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
    ~WebGPU_Renderer() override { Cleanup(); }

    bool Init(IPlatformSurface* surface, int preferredApiHint) override {
        m_surface = surface;
        std::cout << "--- Инициализация WebGPU Рендерера ---" << std::endl;

        // 1. Создаем Instance
        wgpu::InstanceDescriptor instanceDesc{};
        m_instance = wgpu::CreateInstance(&instanceDesc);
        if (!m_instance) {
            std::cerr << "WGPU: Не удалось создать Instance." << std::endl;
            return false;
        }

        // 2. Создаем Surface (абстрагировано)
        wgpu::Surface wgpuSurface = createWgpuSurface();
        if (!wgpuSurface) {
            std::cerr << "WGPU: Не удалось создать Surface." << std::endl;
            return false;
        }

        // 3. Запрашиваем Adapter
        wgpu::RequestAdapterOptions adapterOpts{};
        adapterOpts.compatibleSurface = wgpuSurface;

        // В нативном wgpu-native можно указать предпочитаемый бэкенд
        #ifndef __EMSCRIPTEN__
            // Используем generic int и приводим его к конкретному типу WGPU
            wgpu::BackendType backend = static_cast<wgpu::BackendType>(preferredApiHint);
            adapterOpts.backendType = backend;
            std::cout << "WGPU: Запрос Adapter с бэкендом: " << preferredApiHint << std::endl;
        #else
            std::cout << "WGPU: Запрос Web Adapter." << std::endl;
        #endif

        wgpu::Adapter adapter = m_instance.RequestAdapter(adapterOpts);
        if (!adapter) {
            std::cerr << "WGPU: Не удалось получить Adapter!" << std::endl;
            return false;
        }

        // 4. Запрашиваем Device
        wgpu::DeviceDescriptor deviceDesc{};
        m_device = adapter.RequestDevice(deviceDesc);

        if (!m_device) {
            std::cerr << "WGPU: Не удалось получить Device!" << std::endl;
            return false;
        }

        // 5. Создаем SwapChain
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

        // 1. Получаем следующую текстуру SwapChain
        wgpu::TextureView nextTexture = m_swapChain.GetCurrentTextureView();
        if (!nextTexture) {
            std::cerr << "WGPU: Не удалось получить следующую текстуру SwapChain!" << std::endl;
            return;
        }

        // 2. Создаем CommandEncoder
        wgpu::CommandEncoderDescriptor commandEncoderDesc{};
        wgpu::CommandEncoder encoder = m_device.CreateCommandEncoder(&commandEncoderDesc);

        // 3. Создаем RenderPass (очистка экрана)
        wgpu::RenderPassColorAttachment renderPassColorAttachment{};
        renderPassColorAttachment.view = nextTexture;
        renderPassColorAttachment.loadOp = wgpu::LoadOp::Clear;
        renderPassColorAttachment.storeOp = wgpu::StoreOp::Store;
        // Очищаем в темно-синий цвет, чтобы показать, что WebGPU работает
        renderPassColorAttachment.clearValue = {0.0f, 0.0f, 0.4f, 1.0f};

        wgpu::RenderPassDescriptor renderPassDesc{};
        renderPassDesc.colorAttachmentCount = 1;
        renderPassDesc.colorAttachments = &renderPassColorAttachment;

        wgpu::RenderPassEncoder renderPass = encoder.BeginRenderPass(&renderPassDesc);
        renderPass.End();

        // 4. Отправляем команды
        wgpu::CommandBufferDescriptor cmdBufferDesc{};
        wgpu::CommandBuffer command = encoder.Finish(&cmdBufferDesc);
        m_queue.Submit(1, &command);

        // 5. Представляем текстуру на экран
        m_swapChain.Present();
    }

    void Cleanup() override {
        // WGPU: Очистка происходит через RAII в wgpu-native,
        // но явное освобождение ресурсов (Release) может быть полезно.
        // Здесь мы полагаемся на smart pointers (m_device.Release() и т.д.)
        // или автоматическое управление ресурсами при выходе из области видимости.
    }
};

// =========================================================
// 2.2 ЗАГЛУШКА ДЛЯ РЕНДЕРА VULKAN
// =========================================================

/**
 * @brief Класс-заглушка для демонстрации абстракции.
 * * В реальном проекте здесь будет полная реализация Vulkan.
 */
class Vulkan_Renderer : public IRenderer {
public:
    ~Vulkan_Renderer() override { Cleanup(); }

    bool Init(IPlatformSurface* surface, int preferredApiHint) override {
        std::cout << "--- Инициализация VULKAN Рендерера (Заглушка) ---" << std::endl;
        // Здесь должна быть логика инициализации Vulkan,
        // использующая GetNativeWindow() из IPlatformSurface.
        std::cout << "Vulkan: Заглушка успешно инициализирована." << std::endl;
        return true;
    }

    void Render() override {
        std::cout << "Vulkan: Выполняется заглушечная отрисовка..." << std::endl;
        // Здесь должна быть логика команд Vulkan
    }

    void Cleanup() override {
        // Логика очистки Vulkan
    }
};

// =========================================================
// 3. ГЛАВНЫЙ ЦИКЛ ПРИЛОЖЕНИЯ (МАНИПУЛЯЦИИ ТОЛЬКО ЧЕРЕЗ АБСТРАКЦИИ)
// =========================================================

enum class RendererType {
    WebGPU,
    Vulkan
};

// Глобальное состояние для цикла Emscripten
struct EngineState {
    std::unique_ptr<IPlatformSurface> surface;
    std::unique_ptr<IRenderer> renderer;
};

EngineState g_engineState;

// Функция цикла для Emscripten (Web)
void emscriptenLoop(void* userData) {
    // В Web-билде нам нужно только рендерить, т.к. события SDL обрабатывает Emscripten
    g_engineState.renderer->Render();
}

// Главная функция (точка входа)
int main(int argc, char* argv[]) {
    // 1. ВЫБОР РЕНДЕРЕРА
    RendererType selectedRenderer = RendererType::WebGPU;

    // 2. СОЗДАНИЕ АБСТРАКЦИЙ
    // Используем Фабрику для создания поверхности, не ссылаясь на конкретный класс SDLPlatformSurface
    g_engineState.surface = CreatePlatformSurface();

    if (selectedRenderer == RendererType::WebGPU) {
        g_engineState.renderer = std::make_unique<WebGPU_Renderer>();
    } else if (selectedRenderer == RendererType::Vulkan) {
        g_engineState.renderer = std::make_unique<Vulkan_Renderer>();
    } else {
        std::cerr << "Ошибка: Неизвестный тип рендерера." << std::endl;
        return 1;
    }

    // 3. ИНИЦИАЛИЗАЦИЯ ПОВЕРХНОСТИ
    if (!g_engineState.surface->Init(800, 600, "Abstract Engine Demo")) {
        std::cerr << "Ошибка: Не удалось инициализировать поверхность." << std::endl;
        return 1;
    }

    // 4. ИНИЦИАЛИЗАЦИЯ РЕНДЕРЕРА
    // Для нативных WebGPU выбираем бэкенд Vulkan как предпочтительный.
    // Передаем предпочтение как общий int, чтобы не нарушать абстракцию IRenderer.
    int preferredBackendHint = static_cast<int>(wgpu::BackendType::Vulkan);

    if (!g_engineState.renderer->Init(g_engineState.surface.get(), preferredBackendHint)) {
        std::cerr << "Ошибка: Не удалось инициализировать рендерер." << std::endl;
        return 1;
    }

    // 5. ЗАПУСК ГЛАВНОГО ЦИКЛА
    #ifdef __EMSCRIPTEN__
        // --- WEB LOOP ---
        emscripten_set_main_loop_arg(emscriptenLoop, nullptr, 0, 1);
        // main возвращается, управление передается браузеру
        return 0;
    #else
        // --- NATIVE LOOP ---
        std::cout << "--- Запуск нативного цикла ---" << std::endl;
        while (g_engineState.surface->IsRunning()) {
            if (!g_engineState.surface->HandleEvents()) {
                break; // Событие SDL_QUIT
            }
            g_engineState.renderer->Render();
        }

        // 6. ОЧИСТКА
        g_engineState.renderer->Cleanup();
        g_engineState.surface->Cleanup();
        std::cout << "Приложение завершено." << std::endl;
        return 0;
    #endif
}
