// wgecs/gameplay/src/gameplay/Components.hpp
#pragma once

#include "ECS/Vector3.hpp" // Предполагаем, что Core::Vector3 существует и является POD

namespace Gameplay {

    struct RotationComponent {
        JPH::Quat rotation;
    };

    struct VelocityComponent {
        JPH::Vec3 velocity;
    };

    struct PlayerControlled {}; // Маркерный компонент

    //struct PositionComponent {
    //    Core::Vector3 position; // Предполагаем, что Vector3 содержит float x, y, z
    //};

    struct HealthComponent {
        int currentHealth;
        int maxHealth;
    };

    // Пользовательская структура данных
    struct InventoryComponent {
        uint32_t itemIds[5];   // Простой массив ID предметов
        uint8_t  itemCounts[5]; // Количество каждого предмета
        uint32_t gold;
    };

    // НОВЫЙ КОМПОНЕНТ ДЛЯ ОТСЛЕЖИВАНИЯ СВЯЗИ С GODOT УЗЛАМИ
    struct GodotNodeRefComponent {
        godot::String godot_path; // Путь к Godot-узлу (для идентификации в редакторе)
        int godot_object_id = -1; // ID объекта Godot, если он был создан
    };

} // namespace MyGameComponents