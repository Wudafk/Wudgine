#pragma once

#include <entt/entt.hpp> // Для Entity

#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "ECS/api/iComponent.hpp"
#include "ECS/meta/ComponentTraits.hpp"
#include "../Entity/Entity.hpp"

namespace ECS {
    // Компонент, связывающий Godot Entity ID с EnTT Entity ID
    // Это часть интеграции с внешним движком, а не сетевая логика.
    struct Parent : iComponent<Parent, ID(ECS,Parent)> {
        // int id; // ID сущности в Godot
        ECS::Entity parentEntityId; // ID сущности в ECS (EnTT)

        Parent() {
        }

        Parent(ECS::Entity p_parentEntityId) {
            parentEntityId = p_parentEntityId;
        }

        Parent(int p_parentEntityId) {
            parentEntityId = ECS::Entity(p_parentEntityId);
        }

        // Убедитесь, что ваш enum class определен здесь или в отдельном файле
        enum class ComponentFieldTraits {
            READ_ONLY,
            EDITABLE
        };


        // // Функция для регистрации enum class
        // static void RegisterEnumMeta() {
        //     entt::meta_factory<ComponentFieldTraits>()
        //             .type(entt::hashed_string("ComponentFieldTraits"))
        //             .data<ComponentFieldTraits::READ_ONLY>(entt::hashed_string("READ_ONLY"));
        // }

        static void RegisterMeta() {
            // RegisterEnumMeta();


            entt::meta_factory<Parent>()
                    .type(entt::hashed_string("ECS::Parent"))
                    .ctor<>()
                    .ctor<int>()
                    .data<&Parent::parentEntityId>(MetaPropertyNamesMap::Register("parentEntityId"))
                    .traits<ComponentFieldTraits>(ComponentFieldTraits::READ_ONLY);
            //.custom<ComponentFieldTraits>(ComponentFieldTraits::READ_ONLY);
        }
    };
}
