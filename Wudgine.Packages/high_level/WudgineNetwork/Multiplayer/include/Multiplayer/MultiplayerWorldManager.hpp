#pragma once

#include <memory>
#include <map>

#include "ECS/World.hpp"
#include "ECS/WorldFactory.hpp"
#include "ECS/WorldManager.hpp"

#include "Network/ENetServerNetworkInterface.hpp"

namespace Multiplayer {

    class MultiplayerWorldManager {
    public:
        MultiplayerWorldManager(Core::WorldManager* worldManager, Network::ENetServerNetworkInterface* networkInterface);

        void handlePlayerConnect(uint32_t peerId);
        void handlePlayerDisconnect(uint32_t peerId);



    private:
        Core::WorldManager* worldManager;
        Network::ENetServerNetworkInterface* networkInterface;

        // <<< ИЗМЕНЕНО: WorldFactory теперь находится в Core::
        Core::WorldFactory worldFactory;

        std::map<uint32_t, Core::WorldId> playerPeerToWorldId;
        std::map<uint32_t, entt::entity> playerPeerToEntityId;

        Core::World* lobbyWorld = nullptr;
        Core::WorldId mainGameWorldId = Core::INVALID_WORLD_ID;
    };

} // namespace MyGame