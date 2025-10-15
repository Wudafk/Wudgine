#pragma once

#include "Wudgine.Math/Math.hpp"

#include "ECS/meta/MetaPropertyNamesMap.hpp"

using namespace ECS;

namespace Gameplay {
    struct CircularMotionProcessComponent {
        float currentAngle;
        Math::vec3 initialVector;
    };
}
