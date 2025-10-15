#pragma once
#include "BackendType.hpp"
#include "iCorePlatformSurface.hpp"

namespace Wudgine::Core {
    /**
    * @brief Абстрактный интерфейс для графического рендерера (WebGPU, Vulkan, ...).
     */
    class iCoreRenderBackend {
    public:
        virtual ~iCoreRenderBackend() = default;

        /** * @brief Инициализация рендерера.
         * @param preferredApiHint Общий целочисленный параметр для передачи предпочтений
         * (например, wgpu::BackendType::Vulkan для WebGPU), избегая зависимости от конкретных типов.
         */
        virtual bool Init(iCorePlatformSurface* surface, BackendType::Type preferredApiHint) = 0;
    };
}
