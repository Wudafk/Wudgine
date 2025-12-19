#pragma once
#include <glm/glm.hpp>

#include "ECS/api/iComponent.hpp"

namespace Wudgine::Graphics {
    // struct Viewport : ECS::iComponent<Viewport, ID(Wudgine::Graphics, Viewport)> {
    struct Viewport {
        // Координаты от 0.0 до 1.0 relative to window size
        // x, y - верхний левый угол
        float x = 0.0f;
        float y = 0.0f;
        float width = 1.0f;
        float height = 1.0f;
        bool side = false;
        int zIndex = 0;

        Viewport(float p_x = 0.0f,
                 float p_y = 0.0f,
                 float p_width = 1.0f,
                 float p_height = 1.0f) : x(p_x), y(p_y), width(p_width), height(p_height) {
        }
    };
}
