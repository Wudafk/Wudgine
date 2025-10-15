#pragma once

// Включаем основной заголовочный файл Vulkan
#include <vulkan/vulkan.h>
#include "DI/DIContainer.hpp"

namespace Wudgine::Render::Vulkan {
    template<typename T>
    struct GraphicsQueueOpaqueHandle : public Wu::DI::OpaqueHandle<T> {
    };

    template<typename T>
    struct PresentQueueOpaqueHandle : public Wu::DI::OpaqueHandle<T> {
    };

}
