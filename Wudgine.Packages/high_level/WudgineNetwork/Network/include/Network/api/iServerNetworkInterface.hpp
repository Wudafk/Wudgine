#pragma once

#include "Network/NetworkTypes.hpp" // Для WorldNetworkPacket

namespace Network {
// Добавим новый тип для входящих игровых сообщений
// Это может быть общая структура для всех входящих сетевых команд
// Например, MovementCommand, ShootCommand, etc.
// Или более общий вариант: NetworkIncomingMessage

struct NetworkIncomingMessage {
    uint32_t senderPeerId; // ID пира, от которого пришло сообщение
    uint16_t messageType;  // Тип сообщения (например, ID команды)
    std::vector<uint8_t> data; // Сырые данные сообщения
};

struct NetworkIncomingMessageHeader {
    //MessageType messageType; // Тип сообщения (например, PlayerInput, ClientReady)
    // Дополнительные поля могут быть добавлены здесь, например:
    // uint32_t sequenceNumber; // Номер последовательности для упорядочивания
    // uint32_t timestamp;      // Временная метка сообщения
};


    class iServerNetworkInterface {
    public:
        virtual ~iServerNetworkInterface() = default;

        // Метод для отправки пакета состояния мира
        virtual void sendWorldStatePacket(const Network::WorldNetworkPacket& packet) = 0;

        // --- НОВЫЙ МЕТОД ДЛЯ ПРИЕМА СОБЫТИЙ ---
        // Возвращает вектор всех новых входящих сообщений, которые были обработаны в этот тик
        virtual std::vector<NetworkIncomingMessage> pollIncomingMessages() = 0;

        // Метод для обработки внутренних событий сети (connect, disconnect)
        // Эти события могут быть преобразованы в NetworkIncomingMessage
        // Или обрабатываться прямо здесь, если они не влияют на игровую логику напрямую.
        // Для простоты, пока будем предполагать, что они могут быть частью pollIncomingMessages
        // через специальный messageType.
    };
} // namespace Core