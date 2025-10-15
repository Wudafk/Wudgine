#include "Network/systems/NetworkReceiveSystem.hpp"
//#src "Network/Components.hpp" // Если системы изменяют компоненты

namespace Network {

// Для примера, ID типов сообщений
enum MessageType : uint16_t {
    MessageType_PlayerMovement = 1,
    MessageType_PlayerConnect = 2,
    MessageType_PlayerDisconnect = 3, // ENet disconnect event
    // ...
};

// NetworkReceiveSystem::NetworkReceiveSystem(Network::NetworkComponentTypeRegistry& typeRegistry, Network::iServerNetworkInterface& networkInterface, Core::iCoreWorld* world)
//     : networkInterface(networkInterface),
//         typeRegistry(typeRegistry),
//     Core::iRegisterableSystem<NetworkReceiveSystem>(){
//     // Здесь можно зарегистрировать обработчики для разных типов сообщений
//     // messageHandlers[MessageType_PlayerMovement] = [this](Core::World& w, uint32_t s, const std::vector<uint8_t>& d){ handlePlayerMovementCommand(w, s, d); };
//     // и т.д.
// }

void NetworkReceiveSystem::Update(double deltaTime, const SystemState &systemState, Entity entity) {
    // std::vector<Network::NetworkIncomingMessage> messages = _networkInterface.pollIncomingMessages();

    //Core::CoreECSWorld* ecsWorld = dynamic_cast<Core::CoreECSWorld*>(&world);
    //if (!ecsWorld) {
    //    std::cerr << "NetworkReceiveSystem received a non-CoreECSWorld iCoreWorld instance!" << std::endl;
    //    return;
    //}
    /*
    for (const auto& msg : messages) {
        switch (msg.messageType) {
            case MessageType_PlayerMovement:
                handlePlayerMovementCommand(*ecsWorld, msg.senderPeerId, msg.data);
                break;
            case MessageType_PlayerConnect:
                handlePlayerConnect(*ecsWorld, msg.senderPeerId);
                break;
            case MessageType_PlayerDisconnect:
                handlePlayerDisconnect(*ecsWorld, msg.senderPeerId);
                break;
            // ... другие типы сообщений
            default:
                std::cerr << "Unhandled message type: " << msg.messageType << std::endl;
                break;
        }
    }
    */
}

/*
void NetworkReceiveSystem::handlePlayerMovementCommand(Core::World& world, uint32_t senderId, const std::vector<uint8_t>& data) {
    // Здесь вы преобразуете senderId (ID пира ENet) в ECS Entity ID
    // Возможно, у вас будет какой-то PeerToEntityMappingComponent или мапа
    // Например: entt::entity playerEntity = world.getCoreEntityId(senderId); // Если ID пира это и есть Godot ID
    // Или: entt::entity playerEntity = SomePeerMappingSystem::getEntityForPeer(senderId);

    // Затем десериализуете данные и обновляете компоненты
    if (data.size() >= sizeof(Core::Vector3)) { // Пример
        Core::Vector3 moveDirection;
        std::memcpy(&moveDirection, data.data(), sizeof(Core::Vector3));

        // Пример: найти сущность игрока по Peer ID и обновить её MovementComponent
        // (Это псевдокод, вам нужно будет реализовать поиск сущности)
        auto view = world.registry.view<MyGameComponents::NetworkPeerComponent, MyGameComponents::MovementComponent>();
        for (auto entity : view) {
            const auto& peerComp = view.get<MyGameComponents::NetworkPeerComponent>(entity);
            if (peerComp.peerId == senderId) {
                auto& moveComp = view.get<MyGameComponents::MovementComponent>(entity);
                moveComp.direction = moveDirection; // Обновляем компонент движения
                std::cout << "Player " << senderId << " moved to " << moveDirection.x << std::endl;
                break;
            }
        }
    }
}

void NetworkReceiveSystem::handlePlayerConnect(Core::World& world, uint32_t senderId) {
    std::cout << "Player connected: " << senderId << std::endl;
    // Создать новую сущность для игрока
    int godotId = world.createEntity();
    entt::entity coreId = world.getCoreEntityId(godotId);
    world.setEntityName(coreId, "Player_" + std::to_string(senderId));

    // Добавить компоненты: NetworkPeerComponent, PositionComponent, HealthComponent и т.д.
    world.registry.emplace<MyGameComponents::NetworkPeerComponent>(coreId, senderId);
    world.registry.emplace<MyGameComponents::PositionComponent>(coreId, Core::Vector3(0,0,0));
    world.registry.emplace<MyGameComponents::HealthComponent>(coreId, 100, 100);
    world.registry.emplace<NetworkReplicated>(coreId); // Пометить для репликации
    // ...
}

void NetworkReceiveSystem::handlePlayerDisconnect(Core::World& world, uint32_t senderId) {
    std::cout << "Player disconnected: " << senderId << std::endl;
    // Найти сущность игрока по Peer ID и уничтожить её
    auto view = world.registry.view<MyGameComponents::NetworkPeerComponent>();
    for (auto entity : view) {
        const auto& peerComp = view.get<MyGameComponents::NetworkPeerComponent>(entity);
        if (peerComp.peerId == senderId) {
            world.destroyEntity(world.getGodotEntityId(entity));
            break;
        }
    }
}
*/
} // namespace MyGame