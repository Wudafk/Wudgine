// wgecs/gameplay/src/gameplay/ComponentSerializers.hpp
#pragma once

#include "ECS/iNetworkSerializer.hpp" // Базовый интерфейс из Core
#include "Gameplay/Components.hpp"      // Пользовательские компоненты
#include "ECS/CoreECSWorld.hpp"        // Для Core::NetworkReplicated (if needed, remove if not directly used)
#include "ECS/NetworkTypes.hpp"        // Для NetworkComponentTypeRegistry

#include <vector>
#include <cstring> // Для std::memcpy
#include <iostream> // Для отладки

// Вспомогательная функция для копирования POD-данных в вектор байтов
template<typename T>
std::vector<uint8_t> serializePodToBytes(const T& data) {
    std::vector<uint8_t> bytes(sizeof(T));
    std::memcpy(bytes.data(), &data, sizeof(T));
    return bytes;
}

// --- Реализация сериализатора для PositionComponent ---
class PositionComponentSerializer : public Core::iNetworkComponentSerializer {
public:
    virtual std::type_index getComponentTypeIndex() const override {
        return std::type_index(typeid(MyGameComponents::PositionComponent));
    }

    virtual std::optional<Core::NetworkComponentData> serializeComponent(
        const entt::registry& registry,
        entt::entity entityId,
        const Core::NetworkComponentTypeRegistry& typeRegistry) const override { // <<< ADD 'const' HERE

        if (registry.all_of<MyGameComponents::PositionComponent>(entityId)) {
            const auto& pos = registry.get<MyGameComponents::PositionComponent>(entityId);

            Core::NetworkComponentData data;
            data.typeId = typeRegistry.getId(getComponentTypeIndex());

            data.data = serializePodToBytes(pos.position);

            return data;
        }
        return std::nullopt;
    }
};

/*


// --- Реализация сериализатора для HealthComponent ---
class HealthComponentSerializer : public Core::iNetworkComponentSerializer {
public:
    virtual std::type_index getComponentTypeIndex() const override {
        return std::type_index(typeid(MyGameComponents::HealthComponent));
    }

    virtual std::optional<Core::NetworkComponentData> serializeComponent(
        const entt::registry& registry,
        entt::entity entityId,
        const Core::NetworkComponentTypeRegistry& typeRegistry) const override { // <<< ADD 'const' HERE

        if (registry.all_of<MyGameComponents::HealthComponent>(entityId)) {
            const auto& health = registry.get<MyGameComponents::HealthComponent>(entityId);

            Core::NetworkComponentData data;
            data.typeId = typeRegistry.getId(getComponentTypeIndex());

            data.data.resize(sizeof(int) * 2);
            std::memcpy(data.data.data(), &health.currentHealth, sizeof(int));
            std::memcpy(data.data.data() + sizeof(int), &health.maxHealth, sizeof(int));

            return data;
        }
        return std::nullopt;
    }
};

// --- Реализация сериализатора для InventoryComponent ---
class InventoryComponentSerializer : public Core::iNetworkComponentSerializer {
public:
    virtual std::type_index getComponentTypeIndex() const override {
        return std::type_index(typeid(MyGameComponents::InventoryComponent));
    }

    virtual std::optional<Core::NetworkComponentData> serializeComponent(
        const entt::registry& registry,
        entt::entity entityId,
        const Core::NetworkComponentTypeRegistry& typeRegistry) const override { // <<< ADD 'const' HERE

        if (registry.all_of<MyGameComponents::InventoryComponent>(entityId)) {
            const auto& inventory = registry.get<MyGameComponents::InventoryComponent>(entityId);

            Core::NetworkComponentData data;
            data.typeId = typeRegistry.getId(getComponentTypeIndex());

            data.data = serializePodToBytes(inventory);

            return data;
        }
        return std::nullopt;
    }
};

*/

} // namespace MyGameComponents