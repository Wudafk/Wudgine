#pragma once

#include "../../../ECS/include/ECS/World/WorldManager.hpp"
// #src "Network/ENetServerNetworkInterface.hpp"

#include <memory>
#include <functional>

#include "Network/ServerConfig.hpp"

namespace ECS {
    class WorldFactory;
}

using namespace ECS;

namespace Wudgine::Engine {

    class Engine {
    public:
        Engine();
        ~Engine();

        void Initialize();

        // ИЗМЕНЕНИЕ ЗДЕСЬ: Возвращаем ссылку, а не указатель
        std::shared_ptr<WorldManager> getWorldManager() { return m_worldManager; }
        // Network::ENetServerNetworkInterface* get_network_interface() const { return networkInterface.get(); }
        WorldFactory& SetupLikeEditorWorld(WorldId worldId);
        WorldFactory& SetupLikeSingleWorld(WorldId worldId);
        WorldFactory& SetupLikeMultiplayerWorld(WorldId worldId, const Network::ServerConfig& config);
    private:
        std::shared_ptr<WorldManager> m_worldManager;
        // std::unique_ptr<MyGame::ENetServerNetworkInterface> networkInterface;

        bool _isInitialized = false;
    };

}