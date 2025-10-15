#pragma once

#include <entt/entt.hpp>

#include "ECS/System/iSystem.hpp"

#include "Network/api/iNetworkComponentSerializer.hpp" // Включаем, так как система будет использовать этот интерфейс
#include "Network/components/NetworkReplicatedComponent.hpp" // <--- НОВОЕ: Для NetworkReplicated
#include "Network/NetworkComponentTypeRegistry.hpp"
#include "Network/api/iServerNetworkInterface.hpp"
#include "Network/ENetServerNetworkInterface.hpp"

#include <vector> // Для вектора сериализаторов
#include <map>    // Для удобства доступа к сериализаторам по имени

#include "NetworkReceiveSystem.hpp"
#include "base/BaseNetworkSystem.hpp"
#include "../../../../../ECS/include/ECS/System/SystemDependencyTraits.hpp"

namespace Network {

    class NetworkSendSystem : public BaseNetworkSystem, public iSystem<Sorting<UpdateAfter<NetworkReceiveSystem>>, Filter<>, Constructor<Network::NetworkComponentTypeRegistry, Network::iServerNetworkInterface>> {
    private:
        // SYSTEM_DEPENDENCIES(UpdateAfter<NetworkReceiveSystem>);
        // template <>
        //     struct ConstructorArgs<Network::NetworkSendSystem> {
        //     using type = std::tuple<Network::NetworkComponentTypeRegistry&, Network::iServerNetworkInterface&>;
        // };
    // : public Core::iRegisterableSystem<NetworkSendSystem>, public Core::iUpdatableSystem {
    public:
        // CONSTRUCTOR_ARGS_NEW(Network::NetworkSendSystem, Network::NetworkComponentTypeRegistry&, Network::iServerNetworkInterface*);
        NetworkSendSystem(std::shared_ptr<NetworkComponentTypeRegistry> p_typeRegistry, std::shared_ptr<iServerNetworkInterface> p_networkInterface) : BaseNetworkSystem(p_typeRegistry, p_networkInterface){}

        void Update(double deltaTime, const SystemState &systemState, Entity entity);

    private:
    };

}

