#pragma once

#include "Wudgine.Math/Math.hpp"

namespace Wudgine::Asset {

    struct Vertex {
        Math::vec3 pos;
        Math::vec3 normal;
        Math::vec4 tangent; // ✅ Добавляем tangent
        Math::vec2 texCoord; // ✅ Добавляем texCoord
    };

}