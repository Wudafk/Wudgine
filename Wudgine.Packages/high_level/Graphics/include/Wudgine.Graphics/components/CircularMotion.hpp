#pragma once

//#src "Core/Vector3.hpp" // Предполагаем, что Core::Vector3 существует и является POD
#include "Wudgine.Math/Math.hpp"

#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "ECS/api/iComponent.hpp"
#include "entt/meta/factory.hpp"

using namespace ECS;

namespace Gameplay {
    struct CircularMotion {
        Math::vec3 center;
        Math::vec3 axis;
        bool clockwise;
        float radius;
        float speed;
        float currentAngle;

        // Конструкторы, если нужны для ctor<float, float, float>()
        CircularMotion() : center(0.0f, 0.0f, 0.0f), clockwise(false) {
            speed = 1;
            radius = 2;
            axis = {0,0,1};
        }

        CircularMotion(float inX, float inY, float inZ) : center(inX, inY, inZ), clockwise(false) {
            speed = 1;
            radius = 2;
            axis = {0,0,1};
        }

        CircularMotion(float inX, float inY, float inZ, bool clockwise) : center(inX, inY, inZ), clockwise(clockwise) {
            speed = 1;
            radius = 2;
            axis = {0,0,1};
        }

        CircularMotion(float inX, float inY, float inZ, bool clockwise, float radius, float speed) : center(inX, inY, inZ), clockwise(clockwise), radius(radius), speed(speed) {
            axis = {0,0,1};
        }

        CircularMotion(float inX, float inY, float inZ, bool clockwise, float radius, float speed, float x2, float y2, float z2) : center(inX, inY, inZ), clockwise(clockwise), radius(radius), speed(speed) {
            axis = {x2,y2,z2};
        }

        // This static method provides the offsets directly.
        static std::array<std::size_t, 1> GetOffsets() {
            return {
                offsetof(CircularMotion, center),
            };
        }

        static void RegisterMeta() {
            entt::meta_factory<Gameplay::CircularMotion>()
                    .type(entt::hashed_string("Gameplay::CircularMotion"))
                    .ctor<float, float, float>()
                    .ctor<float, float, float, bool>()
                    .ctor<float, float, float, bool, float, float>()
                    .ctor<float, float, float, bool, float, float, float, float, float>()
                    .data<&CircularMotion::center>(MetaPropertyNamesMap::Register("point"));
                    // .custom<std::vector<std::size_t>>(std::vector<std::size_t>{
                    //     offsetof(Position, x),
                    //     offsetof(Position, y),
                    //     offsetof(Position, z)
                    // });
        }
    };
}
