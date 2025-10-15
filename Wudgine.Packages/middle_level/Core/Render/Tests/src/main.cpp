#include "Platform/SDLPlatformSurface.hpp"
#include "Renderer/Backend/WebGPU/WebGPURenderBackend.hpp"
#include "Renderer/SceneRenderer.hpp"
#include "Renderer/Ultralight/UltralightGPUDriver.hpp"
#include "Renderer/RenderPipeline.hpp"

#include <memory>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        // 1. Слой Платформы
        auto platformSurface = std::make_unique<Wudgine::Core::SDLPlatformSurface>();
        if (!platformSurface->Init(1280, 720, "Wudgine Engine")) {
            throw std::runtime_error("Failed to create platform surface");
        }

        // 2. Слой Бэкенда
        auto renderBackend = std::make_unique<Wudgine::Core::Renderer::WebGPURenderBackend>();
        if (!renderBackend->Init(platformSurface.get(), Wudgine::Core::BackendType::WebGPU)) {
            throw std::runtime_error("Failed to initialize render backend");
        }

        // 3. Слой Потребителей Рендера (зависят от абстракции iRenderBackend)
        auto sceneRenderer = std::make_unique<Wudgine::Core::Renderer::SceneRenderer>(renderBackend.get());
        // auto uiRenderer = std::make_unique<Wudgine::Core::Renderer::UltralightGPUDriver>(renderBackend.get());

        // 4. Слой Оркестрации
        Wudgine::Core::Renderer::RenderPipeline renderPipeline(
            renderBackend.get(),
            sceneRenderer.get(),
            nullptr /* uiRenderer.get() */
        );

        // Главный цикл приложения
        while (platformSurface->IsRunning()) {
            platformSurface->HandleEvents();

            renderPipeline.RenderFrame();
        }

    } catch (const std::exception& e) {
        std::cerr << "An error occurred: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}