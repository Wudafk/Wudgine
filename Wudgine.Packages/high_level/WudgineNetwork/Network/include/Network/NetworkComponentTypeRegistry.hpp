// wgecs/multiplayer/src/multiplayer/NetworkTypes2.hpp
#pragma once

#include <unordered_map>
#include <iostream>
#include <string>
#include <vector>
#include <cstdint> // Для std::uint8_t
#include <typeindex>

#include <entt/entt.hpp> // Для entt::entity (хотя это скорее всего уже включено через CoreECSWorld, но для самодостаточности)

namespace Network { // Пространство имен Core для этих структур может быть изменено на MyGame или Multiplayer

class NetworkComponentTypeRegistry {
public:
    ComponentNetworkId nextId = 1;

    std::unordered_map<std::type_index, ComponentNetworkId> typeToId;
    std::unordered_map<ComponentNetworkId, std::type_index> idToType;
    std::unordered_map<ComponentNetworkId, std::string> idToName;

    template <typename T>
    ComponentNetworkId registerType() {
        return registerTypeByIndex(std::type_index(typeid(T)));
    }

    ComponentNetworkId registerTypeByIndex(std::type_index type) {
        if (typeToId.count(type)) {
            // Type already registered
            return typeToId[type];
        }

        // Register new type
        ComponentNetworkId currentId = nextId++;
        typeToId[type] = currentId;
        idToType.emplace(currentId, type);
        idToName[currentId] = type.name();
        std::cout << "Registered component type: " << type.name() << " with ID: " << currentId << std::endl;
        return currentId;
    }

    // --- Вот правильный шаблонный метод getComponentId ---
    template <typename T>
    ComponentNetworkId getComponentId() const {
        return getComponentId(std::type_index(typeid(T)));
    }
    // ----------------------------------------------------

    // Ваш существующий нешаблонный метод getComponentId (он тоже нужен!)
    ComponentNetworkId getComponentId(std::type_index type) const {
        auto it = typeToId.find(type);
        if (it != typeToId.end()) {
            return it->second;
        }
        std::cerr << "Error: Component type " << type.name() << " not registered for network replication." << std::endl;
        return 0; // Возврат 0 как индикатор ошибки. Убедитесь, что 0 никогда не используется как валидный ID.
    }

    std::type_index getType(ComponentNetworkId id) const {
        auto it = idToType.find(id);
        if (it != idToType.end()) {
            return it->second;
        }
        std::cerr << "Error: Component ID " << id << " not registered." << std::endl;
        return typeid(void); // Возврат typeid(void) как индикатор ошибки
    }
};

}