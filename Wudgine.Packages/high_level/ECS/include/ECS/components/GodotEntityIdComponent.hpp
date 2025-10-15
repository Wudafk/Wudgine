//#pragma once
//
//#include <entt/entt.hpp> // Для Entity
//
//namespace ECS {
//
//    // Компонент, связывающий Godot Entity ID с EnTT Entity ID
//    // Это часть интеграции с внешним движком, а не сетевая логика.
//    struct GodotEntityIdComponent {
//        int id; // ID сущности в Godot
//        Entity core_entity_id; // ID сущности в ECS (EnTT)
//    };
//
//} // namespace ECS