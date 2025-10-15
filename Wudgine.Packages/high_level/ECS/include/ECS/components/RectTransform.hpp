#pragma once

#include "Wudgine.Math/Math.hpp"

#include "ECS/api/iComponent.hpp"

namespace ECS {

    struct RectTransform : iComponent<RectTransform, ID(ECS,RectTransform)> {
        Math::vec2 size;
        Math::vec2 position;

        RectTransform(Math::vec2 size, Math::vec2 position): size(size), position(position) {
        }
    };
}
