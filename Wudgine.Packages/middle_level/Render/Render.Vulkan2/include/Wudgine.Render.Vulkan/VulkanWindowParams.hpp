#pragma once

#include <cstdint>

namespace Wudgine::Render::Vulkan {
    // Структура для хранения параметров уже созданного окна
    struct VulkanWindowParams {
        void* nativeHandle;
        int width;
        int height;
    };
}