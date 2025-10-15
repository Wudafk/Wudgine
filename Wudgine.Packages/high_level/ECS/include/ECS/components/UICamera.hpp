#pragma once

#include "Camera.hpp"
#include "ECS/api/iComponent.hpp"

namespace ECS {
    struct UICamera : iComponent {
        Camera camera;

        UICamera(Camera camera): camera(camera) {
        }
    };
}
