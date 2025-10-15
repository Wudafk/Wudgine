// wgecs/server/ENetServerNetworkInterface.hpp
#pragma once

#include <functional> // Для std::function
// #include <enet.h>
#include <enet/enet.h>
#include "ServerConfig.hpp"
#include "DI/ConstructorArgs.hpp"
#include "Network/api/iServerNetworkInterface.hpp"

namespace Network {

    class ENetServerNetworkInterface : public Network::iServerNetworkInterface {
    public:
        // CONSTRUCTOR_ARGS_NEW(Network::ENetServerNetworkInterface);
        ENetServerNetworkInterface(ServerConfig p_config);//uint16_t port, size_t maxClients
        ~ENetServerNetworkInterface() override;

        void sendWorldStatePacket(const Network::WorldNetworkPacket& packet) override;
        std::vector<Network::NetworkIncomingMessage> pollIncomingMessages() override;

        // --- НОВОЕ: Типы колбэков для событий подключения/отключения ---
        using OnConnectCallback = std::function<void(uint32_t peerId)>;
        using OnDisconnectCallback = std::function<void(uint32_t peerId)>;

        // --- НОВОЕ: Методы для регистрации колбэков ---
        void setOnConnectCallback(OnConnectCallback callback) { onConnectCallback_ = std::move(callback); }
        void setOnDisconnectCallback(OnDisconnectCallback callback) { onDisconnectCallback_ = std::move(callback); }

    private:
        ENetHost* serverHost;
        ServerConfig _config;

        OnConnectCallback onConnectCallback_;
        OnDisconnectCallback onDisconnectCallback_;

        void handleENetReceive(ENetEvent& event, std::vector<Network::NetworkIncomingMessage>& messages);
    };

} // namespace MyGame

