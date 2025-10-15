// wgecs/network/ENetServerNetworkInterface.cpp
#include <iostream>
#include <cstdint>
#include <cstring> // Для std::memcpy
#include <stdexcept> // Для std::runtime_error

#include "Network/NetworkTypes.hpp" // Для WorldNetworkPacket и NetworkComponentData
#include "Network/ENetServerNetworkInterface.hpp"

namespace Network { // Обратите внимание: пространство имен теперь Multiplayer

ENetServerNetworkInterface::ENetServerNetworkInterface(ServerConfig p_config)
    : serverHost(nullptr), _config(p_config) {
    uint16_t port = _config.port;
    size_t maxClients = _config.maxClients;
    ENetAddress address;

    if (_config.address.empty() || _config.address == "0.0.0.0") {
        address.host = ENET_HOST_ANY;
    } else {
        enet_address_set_host(&address, _config.address.c_str());
    }
    enet_address_set_host(&address, _config.address.c_str());
    // address.host = ENET_HOST_ANY; // Listen on all available network interfaces
    address.port = port;

    serverHost = enet_host_create(&address, maxClients, 2, 0, 0); // 2 канала (надежный и ненадежный)

    if (serverHost == nullptr) {
        // throw std::runtime_error("Failed to create ENet server host.");
    }
    std::cout << "ENet server listening on port " << port << " with max clients " << maxClients << std::endl;
}

ENetServerNetworkInterface::~ENetServerNetworkInterface() {
    if (serverHost != nullptr) {
        enet_host_destroy(serverHost);
        serverHost = nullptr;
        std::cout << "ENet server host destroyed." << std::endl;
    }
}

void ENetServerNetworkInterface::sendWorldStatePacket(const Network::WorldNetworkPacket& packet) {
    if (serverHost == nullptr) {
        std::cerr << "Error: Cannot send packet, ENet host is not initialized." << std::endl;
        return;
    }

    // Здесь мы сериализуем WorldNetworkPacket в один большой буфер.
    // Это очень упрощенная сериализация. Для продакшн-кода используйте более надежные библиотеки
    // (например, Protocol Buffers, FlatBuffers, Cap'n Proto) или кастомный протокол.

    // 1. Рассчитываем общий размер буфера
    size_t total_size = 0;
    // Сначала размер количества обновлений компонентов
    total_size += sizeof(uint32_t); // Для количества NetworkComponentData

    for (const auto& comp_data : packet.componentUpdates) {
        total_size += sizeof(entt::entity);       // entityId
        total_size += sizeof(ComponentNetworkId); // componentId
        total_size += sizeof(uint32_t);           // Размер вектора данных (std::vector<std::byte> data)
        total_size += comp_data.data.size();      // Сами данные компонента
        total_size += sizeof(bool);               // is_removed
    }

    // 2. Создаем буфер и записываем данные
    std::vector<std::byte> buffer(total_size);
    size_t offset = 0;

    uint32_t num_updates = static_cast<uint32_t>(packet.componentUpdates.size());
    std::memcpy(buffer.data() + offset, &num_updates, sizeof(uint32_t));
    offset += sizeof(uint32_t);

    for (const auto& comp_data : packet.componentUpdates) {
        // Записываем entityId
        entt::entity current_entity_id = comp_data.entityId;
        std::memcpy(buffer.data() + offset, &current_entity_id, sizeof(entt::entity));
        offset += sizeof(entt::entity);

        // Записываем componentId
        ComponentNetworkId current_comp_id = comp_data.componentId;
        std::memcpy(buffer.data() + offset, &current_comp_id, sizeof(ComponentNetworkId));
        offset += sizeof(ComponentNetworkId);

        // Записываем размер данных компонента
        uint32_t data_size = static_cast<uint32_t>(comp_data.data.size());
        std::memcpy(buffer.data() + offset, &data_size, sizeof(uint32_t));
        offset += sizeof(uint32_t);

        // Записываем сами данные компонента
        if (data_size > 0) {
            std::memcpy(buffer.data() + offset, comp_data.data.data(), data_size);
            offset += data_size;
        }

        // Записываем is_removed
        bool current_is_removed = comp_data.is_removed;
        std::memcpy(buffer.data() + offset, &current_is_removed, sizeof(bool));
        offset += sizeof(bool);
    }

    // 3. Создаем ENetPacket и отправляем
    // ENET_PACKET_FLAG_RELIABLE для гарантированной доставки (для состояния мира обычно нужно)
    ENetPacket* enet_packet = enet_packet_create(buffer.data(), buffer.size(), ENET_PACKET_FLAG_RELIABLE);

    // Отправляем всем подключенным пирам на канале 0 (надежный канал)
    // Можно использовать enet_host_broadcast для отправки всем
    // Или enet_peer_send для отправки конкретному пиру
    enet_host_broadcast(serverHost, 0, enet_packet);
    // std::cout << "Sent world state packet of size " << buffer.size() << " bytes with "
    //           << packet.componentUpdates.size() << " component updates." << std::endl;
}


std::vector<Network::NetworkIncomingMessage> ENetServerNetworkInterface::pollIncomingMessages() {
    std::vector<Network::NetworkIncomingMessage> messages;
    ENetEvent event;

    // enet_host_service с таймаутом 0 делает неблокирующий опрос
    while (enet_host_service(serverHost, &event, 0) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT:
                std::cout << "A new client connected from "
                          << event.peer->address.host << ":" << event.peer->address.port << std::endl;
                // Вызываем колбэк для подключения
                if (onConnectCallback_) {
                    // Используем event.peer->connectID как уникальный ID пира
                    onConnectCallback_(event.peer->connectID);
                }
                break;

            case ENET_EVENT_TYPE_DISCONNECT:
                std::cout << "Client disconnected." << std::endl;
                // Вызываем колбэк для отключения
                if (onDisconnectCallback_) {
                    onDisconnectCallback_(event.peer->connectID);
                }
                break;

            case ENET_EVENT_TYPE_RECEIVE:
                handleENetReceive(event, messages);
                enet_packet_destroy(event.packet); // Освобождаем пакет после обработки
                break;

            case ENET_EVENT_TYPE_NONE:
                break;
        }
    }
    return messages;
}


void ENetServerNetworkInterface::handleENetReceive(ENetEvent& event, std::vector<Network::NetworkIncomingMessage>& messages) {
    /*
    // Здесь вы будете десериализовать входящие пакеты
    // На данный момент мы просто выводим информацию, но в реальной игре
    // здесь будет логика обработки команд игрока (движение, действия и т.д.).
    std::cout << "Packet received from " << event.peer->address.host << ":" << event.peer->address.port
              << " on channel " << static_cast<uint32_t>(event.channelID)
              << " of length " << event.packet->dataLength << " bytes." << std::endl;

    // Пример: если ожидается, что пакеты содержат NetworkIncomingMessage
    // (это очень упрощенно, в реальной системе будет заголовок пакета, определяющий тип данных)
    if (event.packet->dataLength >= sizeof(Network::NetworkIncomingMessageHeader)) {
        Network::NetworkIncomingMessageHeader header;
        std::memcpy(&header, event.packet->data, sizeof(Network::NetworkIncomingMessageHeader));

        // Сейчас мы просто копируем весь пакет как "сырые данные сообщения"
        // В реальной системе тут была бы полноценная десериализация
        std::vector<std::byte> raw_data(event.packet->dataLength);
        std::memcpy(raw_data.data(), event.packet->data, event.packet->dataLength);

        messages.push_back({event.peer->connectID, header.messageType, raw_data});

        // Дополнительная логика обработки сообщения по его типу
        // Например, если header.messageType == MessageType::PlayerInput,
        // десериализовать структуру PlayerInput и передать ее в соответствующую систему.
    }
    */
}


} // namespace Multiplayer