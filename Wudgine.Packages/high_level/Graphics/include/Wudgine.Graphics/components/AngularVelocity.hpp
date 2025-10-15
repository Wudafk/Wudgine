#pragma once

#include "Wudgine.Math/Math.hpp"

#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "ECS/api/iComponent.hpp"
#include "entt/meta/factory.hpp"

using namespace ECS;

namespace Gameplay {
    struct AngularVelocity {
        Math::vec3 value;

        AngularVelocity() : value(0.0f, 0.0f, 0.0f) {
        }

        AngularVelocity(float x, float y, float z) : value(x, y, z) {
        }

        // This static method provides the offsets directly.
        static std::array<std::size_t, 1> GetOffsets() {
            return {
                offsetof(AngularVelocity, value),
            };
        }

        static void RegisterMeta() {
            entt::meta_factory<Gameplay::AngularVelocity>()
                    .type(entt::hashed_string("Gameplay::AngularVelocity"))
                    .ctor<float, float, float>()
                    .data<&AngularVelocity::value>(MetaPropertyNamesMap::Register("value"));
                    // .custom<std::vector<std::size_t>>(std::vector<std::size_t>{
                    //     offsetof(Position, x),
                    //     offsetof(Position, y),
                    //     offsetof(Position, z)
                    // });
        }
    };
}
