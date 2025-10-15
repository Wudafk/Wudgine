#pragma once
#include "Gameplay/components/Name.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/PositionComponent2D.hpp"
#include "Gameplay/components/Rotation.hpp"

namespace Gameplay {
    // Центральная функция для инициализации мета-данных всех игровых компонентов.
    [[maybe_unused]]
    static void InitializeAllComponentMeta() {
        // Вызываем индивидуальные функции мета-регистрации для каждого компонента
        Position::RegisterMeta();
        Rotation::RegisterMeta();

        PositionComponent2D::RegisterMeta();
        // Gameplay::register_health_component_meta();
        // Gameplay::register_rotation_component_meta();
        // Gameplay::register_velocity_component_meta();
        Name::RegisterMeta();
        // Gameplay::register_player_controlled_meta();
        // Gameplay::register_godot_node_ref_component_meta();

        // std::cout << "All gameplay components meta-data initialized." << std::endl; // Для отладки
    }
}
