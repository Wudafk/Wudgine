// wgecs/network/src/multiplayer/NetworkTypes.hpp
#pragma once

#include <unordered_map>
#include <iostream>
#include <string>
#include <vector>
#include <cstdint> // Для std::uint8_t
#include <typeindex>

#include <entt/entt.hpp> // Для entt::entity (хотя это скорее всего уже включено через CoreECSWorld, но для самодостаточности)

namespace Network { // Пространство имен Core для этих структур может быть изменено на MyGame или Multiplayer

// ВНИМАНИЕ: Если вы хотите, чтобы эти структуры были строго привязаны к MyGame/Multiplayer
// то измените namespace Core на namespace MyGame или namespace MyGame::Network.
// Пока оставим Core, чтобы не ломать существующие зависимости в NetworkReceiveSystem/NetworkSendSystem
// и NetworkWorldReplicator, но помните, что это соглашение.

// Числовой ID для каждого реплицируемого типа компонента.
using ComponentNetworkId = uint16_t; // Или uint32_t, если ожидается очень много типов

struct NetworkComponentData {
    entt::entity         entityId;   // The ECS entity ID this component belongs to
    ComponentNetworkId   componentId; // Numeric ID of the component type
    std::vector<std::byte> data;       // Raw serialized component data (empty if is_removed is true)
    bool                 is_removed; // True if the component was removed from the entity
    // False if added or updated.
};

/*
//TODO: МОжет быть оставить для спавна сущности на клиентах, чтобы сэкономить на повторяющихся entityId
struct NetworkEntityUpdate {
    uint32_t entityId; // Core ID сущности
    std::vector<NetworkComponentData> components;
};
*/


// Представляет пакет, содержащий реплицированное состояние мира
struct WorldNetworkPacket {
    // Здесь могут быть номер последовательности, временная метка и т.д.
    std::vector<NetworkComponentData> componentUpdates;
    // Добавьте другие типы данных, если нужно, например, RPC-вызовы, создание/удаление сущностей
};


/*
// Простая структура для представления сетевого пакета (для отдельных сообщений)
struct NetworkPacket {
    int entityId;             // Godot ID сущности, если применимо
    std::string componentName; // Имя компонента, если применимо
    std::vector<std::uint8_t> data; // Сырые данные
    // Добавьте другие поля: packetType, sequenceNumber, senderClientId и т.д.
};
*/

// enum class PacketType { // Пример, если понадобится
//     ComponentUpdate,
//     EntityCreate,
//     EntityDestroy,
//     RPC,
//     // ...
// };



} // namespace Core (или MyGame::Network)