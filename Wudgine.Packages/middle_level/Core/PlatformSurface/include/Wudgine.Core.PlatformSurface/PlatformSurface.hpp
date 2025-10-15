#pragma once

#include <webgpu/webgpu.hpp>
#include <iostream>
#include <memory>
#include <string>
#include <map>

// Внешний интерфейс, который мы реализуем
#include "Wudgine.Core/Core/iCorePlatformSurfaceCore.hpp"

// Включаем заголовки SDL/Emscripten
#ifdef __EMSCRIPTEN__
    #include <emscripten/html5.h>
#else
    // В SDL3 это по-прежнему основные заголовки
    #include <SDL.h>
    #include <SDL_syswm.h>
#endif

class SDLPlatformSurfaceCore : public Wudgine::Core::iCorePlatformSurfaceCore {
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
            std::cout << "Платформа: Web/Emscripten (SDL3). Canvas будет создан автоматически." << std::endl;
            return true;
        #else
            // Нативная инициализация SDL
            if (SDL_Init(SDL_INIT_VIDEO) < 0) {
                std::cerr << "Не удалось инициализировать SDL: " << SDL_GetError() << std::endl;
                return false;
            }

            // SDL3: SDL_CreateWindow больше не принимает аргументы позиции (x, y).
            // Центрирование происходит по умолчанию.
            m_window = SDL_CreateWindow(
                title.c_str(),
                width, height,
                // Флаги SDL3: SDL_WINDOW_HIGH_PIXEL_DENSITY заменяет SDL_WINDOW_ALLOW_HIGHDPI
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
            // SDL3: Для получения нативного дескриптора обычно используется SDL_GetWindowWMInfo
            // Но для WebGPU/Vulkan/Metal часто достаточно передать сам SDL_Window* // или использовать специальные функции SDL для WGPU. Оставляем SDL_Window*.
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
                // SDL_GetWindowSizeInPixels - это новый правильный метод.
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
                // SDL3: Константа SDL_QUIT заменена на SDL_EVENT_QUIT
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
