#pragma once

#include "Wudgine.Math/Math.hpp"
#include "ECS/api/iComponent.hpp"

using namespace ECS;

namespace Gameplay {
    struct ScreenPosition : iComponent<ScreenPosition, ID(Gameplay, ScreenPosition)> {
    public:
        float x;
        float y;

    public:
        ScreenPosition() : x(0.0f), y(0.0f) {
        }

        ScreenPosition(float x, float y) : x(x), y(y) {
        }
    };
}
