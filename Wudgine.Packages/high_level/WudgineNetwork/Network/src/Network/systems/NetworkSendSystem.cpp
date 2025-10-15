// #include "ECS/api/iCoreWorld.hpp"
#include "../../../../../ECS/include/ECS/World/World.hpp"

#include "Network/NetworkTypes.hpp" // Для NetworkReplicated, WorldNetworkPacket
#include "Network/systems/NetworkSendSystem.hpp"

namespace Network {
    // // *** КРИТИЧНО: ДОБАВЬТЕ ЭТО ОПРЕДЕЛЕНИЕ, если в заголовке есть "virtual ~NetworkSendSystem();" ***
    // Network::NetworkSendSystem::~NetworkSendSystem()
    // {
    //     // Тело деструктора. Может быть пустым, если нет специфической логики очистки.
    // }

    void NetworkSendSystem::Update(double deltaTime, const SystemState &systemState, Entity entity) {
        // Поскольку CoreECSWorld наследует iCoreWorld, мы можем безопасно привести тип
        // для доступа к специфичным для CoreECSWorld методам, как getReplicatedWorldState.
        // В более строгом дизайне, getReplicatedWorldState мог бы быть методом iCoreWorld.

        // Core::CoreECSWorld* ecsWorld = dynamic_cast<Core::World*>(&world);
        // if (!ecsWorld) {
        //     // Этого не должно произойти, если мы передаем CoreECSWorld
        //     std::cerr << "NetworkSendSystem received a non-CoreECSWorld iCoreWorld instance!" << std::endl;
        //     return;
        // }

        // Network::WorldNetworkPacket packet = _world.getReplicatedWorldState();
        // _networkInterface.sendWorldStatePacket(packet);
    }
} // namespace MyGame
