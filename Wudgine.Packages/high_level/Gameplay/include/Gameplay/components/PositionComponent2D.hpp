// wgecs/gameplay/src/gameplay/Components.hpp
#pragma once

//#src "Core/Vector3.hpp" // Предполагаем, что Core::Vector3 существует и является POD
#include <Jolt/Jolt.h>

#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "ECS/api/iComponent.hpp"
#include "entt/meta/factory.hpp"

    // struct Vec2D {
    //     float x;
    //     float y;
    // };

    using namespace ECS;

namespace Gameplay {

    struct PositionComponent2D {
    public: // Делаем поля приватными для инкапсуляции
        float x; // Используем префикс 'm_' для членов, чтобы отличить их
        float y;

        // Vec2D getPosition() const {
        //     return Vec2D(x,y);
        // }

    public:
        // Геттеры и сеттеры (добавьте их, если их нет)
        float GetX() const { return x; }
        void SetX(float val) { x = val; }

        float GetY() const { return y; }
        void SetY(float val) { y = val; }

        // Конструкторы, если нужны для ctor<float, float, float>()
        PositionComponent2D() : x(0.0f), y(0.0f) {}
        PositionComponent2D(float inX, float inY) : x(inX), y(inY) {}

        // static void RegisterMeta() {
        //     entt::meta_factory<Gameplay::PositionComponent2D>()
        //             .type(entt::hashed_string("Gameplay::PositionComponent2D"))
        //             .ctor<float, float>()
        //             .data<&PositionComponent2D::x>(MetaPropertyNamesMap::Register("x"))
        //             .data<&PositionComponent2D::y>(MetaPropertyNamesMap::Register("y"));
        // }

    };


} // namespace MyGameComponents