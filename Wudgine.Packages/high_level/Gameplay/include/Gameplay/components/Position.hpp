#pragma once

#include "Wudgine.Math/Math.hpp"
#include "ECS/api/iComponent.hpp"

using namespace ECS;


namespace Gameplay {
    struct Position : iComponent<Position, ID(Gameplay, Position)> {
    public:
        float x;
        float y;
        float z;

        Math::vec3 getPosition() const {
            return Math::vec3(x, y, z);
        }

    public:
        float GetX() const { return x; }
        void SetX(float val) { x = val; }

        float GetY() const { return y; }
        void SetY(float val) { y = val; }

        float GetZ() const { return z; }
        void SetZ(float val) { z = val; }

        Position() : x(0.0f), y(0.0f), z(0.0f) {
        }

        Position(float x, float y, float z) : x(x), y(y), z(z) {
        }
    };
}
