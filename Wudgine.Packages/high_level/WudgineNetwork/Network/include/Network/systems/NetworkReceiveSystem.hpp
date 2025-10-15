#pragma once

#include "base/BaseNetworkSystem.hpp"
#include "ECS/System/iSystem.hpp"
#include "../../../../../ECS/include/ECS/World/World.hpp"

#include "Network/api/iServerNetworkInterface.hpp"
#include "Network/api/iNetworkComponentSerializer.hpp"
#include "Network/NetworkTypes.hpp"
#include "Network/NetworkComponentTypeRegistry.hpp"
#include "Network/components/NetworkReplicatedComponent.hpp"

namespace Network {
    class NetworkReceiveSystem : public BaseNetworkSystem, public iSystem<Sorting<>, Filter<>, Constructor<Network::NetworkComponentTypeRegistry, Network::iServerNetworkInterface>> {
    public:

        NetworkReceiveSystem(std::shared_ptr<NetworkComponentTypeRegistry> p_typeRegistry, std::shared_ptr<iServerNetworkInterface> p_networkInterface) : BaseNetworkSystem(p_typeRegistry, p_networkInterface){}

        void Update(double deltaTime, const SystemState &systemState, Entity entity);

        // private:

        // Возможно, здесь будет очередь для команд, которые нужно обработать в этом тике
        // std::vector<NetworkIncomingMessage> pendingMessages;

        // Сюда можно добавить маппинг для десериализации команд
        // std::unordered_map<uint16_t, std::function<void(Core::iCoreWorld&, uint32_t senderId, const std::vector<uint8_t>&)>> messageHandlers;

        // Пример обработчика команды
    };
}

// CONSTRUCTOR_ARGS(Network::NetworkReceiveSystem, Network::NetworkComponentTypeRegistry&, Network::iServerNetworkInterface*);
