#include <iostream>
#include <stdexcept>

#include "Gameplay/components/NameComponent.hpp"
#include "Gameplay/components/PositionComponent.hpp"

#include "Network/NetworkTypes.hpp"
#include "Network/components/NetworkReplicatedComponent.hpp"

#include "Multiplayer/MultiplayerWorldManager.hpp"

namespace Multiplayer {

MultiplayerWorldManager::MultiplayerWorldManager(Core::WorldManager* worldManager, Network::ENetServerNetworkInterface* networkInterface)
    : worldManager(worldManager),
      networkInterface(networkInterface),
      // Инициализируем MyGame::NetworkWorldFactory
      // Он автоматически вызовет конструктор базового Core::WorldFactory
      worldFactory() {
    if (!worldManager || !networkInterface) {
        throw std::runtime_error("MultiplayerWorldManager requires valid WorldManager and NetworkInterface pointers.");
    }
    std::cout << "MultiplayerWorldManager initialized." << std::endl;

    networkInterface->setOnConnectCallback([this](uint32_t peerId) {
        this->handlePlayerConnect(peerId);
    });

    networkInterface->setOnDisconnectCallback([this](uint32_t peerId) {
        this->handlePlayerDisconnect(peerId);
    });
}

void MultiplayerWorldManager::handlePlayerConnect(uint32_t peerId) {
    std::cout << "MultiplayerWorldManager: Peer connected (ID: " << peerId << ")\n";

    if (mainGameWorldId == Core::INVALID_WORLD_ID) {
        std::cerr << "Error: Main game world not initialized, cannot add player " << peerId << std::endl;
        return;
    }

    Core::World* targetWorld = worldManager->getWorld(mainGameWorldId);
    if (!targetWorld) {
        std::cerr << "Error: Main game world with ID " << mainGameWorldId << " not found for player " << peerId << std::endl;
        return;
    }

    /*
    entt::entity newPlayerEntity = targetWorld->createEntity();
    targetWorld->registry.emplace<Gameplay::NameComponent>(newPlayerEntity, "Player_" + std::to_string(peerId));
    targetWorld->registry.emplace<Gameplay::PositionComponent>(newPlayerEntity, JPH::Vec3(0.0f, 10.0f, 0.0f));
    targetWorld->registry.emplace<Multiplayer::NetworkReplicatedComponent>(newPlayerEntity);

    playerPeerToWorldId[peerId] = mainGameWorldId;
    playerPeerToEntityId[peerId] = newPlayerEntity;

    std::cout << "MultiplayerWorldManager: Created entity " << static_cast<uint32_t>(newPlayerEntity) << " for peer " << peerId << " in world " << mainGameWorldId << std::endl;
    */

}

void MultiplayerWorldManager::handlePlayerDisconnect(uint32_t peerId) {
    std::cout << "MultiplayerWorldManager: Peer disconnected (ID: " << peerId << ")\n";

    auto worldIt = playerPeerToWorldId.find(peerId);
    if (worldIt == playerPeerToWorldId.end()) {
        std::cerr << "Error: Disconnected peer " << peerId << " not associated with any world." << std::endl;
        return;
    }
    Core::WorldId disconnectedWorldId = worldIt->second;
    Core::World* targetWorld = worldManager->getWorld(disconnectedWorldId);

    if (!targetWorld) {
        std::cerr << "Error: World " << disconnectedWorldId << " not found for disconnected peer " << peerId << std::endl;
        return;
    }

    auto entityIt = playerPeerToEntityId.find(peerId);
    if (entityIt != playerPeerToEntityId.end()) {
        entt::entity playerEntity = entityIt->second;
        if (targetWorld->getRegistry().valid(playerEntity)) {
            targetWorld->destroyEntity(playerEntity);
            std::cout << "MultiplayerWorldManager: Destroyed entity " << static_cast<uint32_t>(playerEntity) << " for disconnected peer " << peerId << " in world " << disconnectedWorldId << std::endl;
        } else {
            std::cerr << "Warning: Entity " << static_cast<uint32_t>(playerEntity) << " for disconnected peer " << peerId << " was already invalid/destroyed." << std::endl;
        }
        playerPeerToEntityId.erase(entityIt);
    } else {
        std::cerr << "Warning: No entity found for disconnected peer " << peerId << "." << std::endl;
    }

    playerPeerToWorldId.erase(worldIt);
}

} // namespace MyGame