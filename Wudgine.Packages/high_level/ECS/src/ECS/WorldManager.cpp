#include "../../include/ECS/World/WorldManager.hpp"
#include <iostream>

namespace ECS {

WorldManager::WorldManager() {
    std::cout << "WorldManager initialized." << std::endl;
}

WorldManager::~WorldManager() {
    std::cout << "WorldManager shutting down. Destroying " << worlds.size() << " worlds." << std::endl;
    worlds.clear(); // std::unique_ptr позаботятся об удалении CoreECSWorld
}

WorldId WorldManager::createWorld() {
    WorldId newId = nextWorldId++;
    // Создаем новый CoreECSWorld.
    // Если CoreECSWorld требует какие-то начальные параметры (например, размеры карты),
    // их можно передавать здесь.
    worlds[newId] = std::make_shared<World>();
    std::cout << "Created new world with ID: " << newId << std::endl;
    return newId;
}

WorldId WorldManager::addManagedWorld(std::unique_ptr<World> world) {
    if (!world) {
        DEBUG::Warning("Attempted to add a null CoreECSWorld to WorldManager.");
        return INVALID_WORLD_ID; // Return an invalid ID if the world is null
    }

    WorldId newId = nextWorldId++;
    worlds[newId] = std::move(world); // Take ownership of the unique_ptr
    std::cout << "Added pre-existing world with ID: " << newId << std::endl;
    return newId;
}

void WorldManager::destroyWorld(WorldId id) {
    auto it = worlds.find(id);
    if (it != worlds.end()) {
        worlds.erase(it); // unique_ptr автоматически удалит CoreECSWorld
        std::cout << "Destroyed world with ID: " << id << std::endl;
    } else {
        std::cerr << "Warning: Attempted to destroy non-existent world with ID: " << id << std::endl;
    }
}

std::shared_ptr<World> WorldManager::getWorld(WorldId id) {
    auto it = worlds.find(id);
    if (it != worlds.end()) {
        return it->second;
    }
    return nullptr;
}

//const World* WorldManager::getWorld(WorldId id) const {
//    auto it = worlds.find(id);
//    if (it != worlds.end()) {
//        return it->second.get();
//    }
//    return nullptr;
//}

} // namespace ECS