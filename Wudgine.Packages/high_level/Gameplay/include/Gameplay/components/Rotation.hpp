#pragma once

#include "Wudgine.Math/Math.hpp"

#include "ECS/api/iComponent.hpp"

using namespace ECS;

namespace Gameplay {
    struct Rotation : iComponent<Rotation, ID(Gameplay,Rotation)> {
    public:
        Math::quat value;

        // Конструкторы, если нужны для ctor<float, float, float>()
        // Rotation() : value() {
        // }

        Rotation(float x, float y, float z, float w) : value(x, y, z, w) {
        }

        // Rotation(float roll, float pitch, float yaw) {
        //     value = Math::quat(Math::vec3(roll, pitch, yaw));
        // }
    };
}
