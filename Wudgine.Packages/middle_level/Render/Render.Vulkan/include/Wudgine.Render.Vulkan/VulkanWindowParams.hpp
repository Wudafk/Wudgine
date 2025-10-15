#pragma once
#include <cstdint>

#include "iVulkanWindow.hpp"

namespace Wudgine::Render::Vulkan {
    // Структура для хранения параметров уже созданного окна
    struct VulkanWindowParams {
        std::shared_ptr<iVulkanWindow> window;
        int width;
        int height;
    };
}
