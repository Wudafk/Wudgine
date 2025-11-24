#pragma once
#include <glm/glm.hpp>

namespace Wudgine::Graphics {
    struct Viewport {
        // Координаты от 0.0 до 1.0 relative to window size
        // x, y - верхний левый угол
        float x = 0.0f;
        float y = 0.0f;
        float width = 1.0f;
        float height = 1.0f;
    };
}