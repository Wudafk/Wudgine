#include "ECS/World/World.hpp"
#include "ECS/World/WorldFactory.hpp"
#include "Gameplay/components/Position.hpp"
#include "Network/NetworkWorldConfigurator.hpp"
#include "Network/serializers/NetworkPositionComponentSerializer.hpp"
#include "Network/systems/NetworkReceiveSystem.hpp"
#include "Network/systems/NetworkSendSystem.hpp"

namespace Network {
    void InitializeAllSystemCreation(WorldFactory &factory, World& world) {
        // auto& configurator = world.getContainer().Resolve<NetworkWorldConfigurator>();

        // configurator.registerNetworkComponentSerializerCreator<Gameplay::PositionComponent>([]() {
        //     return std::make_unique<NetworkPositionComponentSerializer>();
        // });

        // // Core::WorldFactory factory = world.getWorldFactory();
        // configurator.Setup(world);
        //
        // world.RegisterDependency<NetworkComponentTypeRegistry>();
        // world.RegisterDependency<ServerConfig>(configurator.getServerConfig());
        // world.RegisterDependency<ENetServerNetworkInterface>();
        // world.RegisterSystem<NetworkReceiveSystem>();
        // world.RegisterSystem<NetworkSendSystem>();
    }
}
