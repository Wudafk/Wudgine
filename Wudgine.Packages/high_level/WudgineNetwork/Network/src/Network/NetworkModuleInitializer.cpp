// #include <iostream>
//
// #include "Network/serializers/NetworkPositionComponentSerializer.hpp"
//
// #include "Network/systems/NetworkReceiveSystem.hpp"
// #include "Network/systems/NetworkSendSystem.hpp"
// #include "Network/ServerConfig.hpp"
//
// #include "Network/NetworkModuleInitializer.hpp"
// #include "Network/NetworkWorldConfigurator.hpp"
//
// namespace Network {
//
// void NetworkModuleInitializer::Initialize(Core::World& world, Network::NetworkWorldConfigurator& configurator, Network::NetworkComponentTypeRegistry& typeRegistry, Network::iServerNetworkInterface& networkInterface) {
//     std::cout << "Network::InitializeNetworkModule: Registering network components and systems with WorldFactory." << std::endl;
//     //
//     // configurator.registerNetworkComponentSerializerCreator<Gameplay::PositionComponent>([]() {
//     //     // Теперь компилятор должен знать, как создать этот класс
//     //     return std::make_unique<Network::NetworkPositionComponentSerializer>();
//     // });
//     //
//     // Core::WorldFactory factory = world.getWorldFactory();
//     // configurator.Setup(world);
//     //
//     // world.RegisterDependency<NetworkComponentTypeRegistry>();
//     // world.RegisterDependency<Network::ServerConfig>(configurator.getServerConfig());
//     // world.RegisterDependency<ENetServerNetworkInterface>();
//     // world.RegisterSystem<NetworkReceiveSystem>();
//     // world.RegisterSystem<NetworkSendSystem>();
//     // // Регистрируем создатели систем
//     // factory.registerSystemCreator("NetworkReceiveSystem", [&world, &typeRegistry, &networkInterface]() {
//     //     return new Network::NetworkReceiveSystem(world, typeRegistry, networkInterface); // Возвращаем unique_ptr<ISystem>
//     // });
//     // factory.registerSystemCreator("NetworkSendSystem", [&world, &typeRegistry, &networkInterface]() {
//     //     return new Network::NetworkSendSystem(world, typeRegistry, networkInterface); // Возвращаем unique_ptr<ISystem>
//     // });
// }
//
// } // namespace Multiplayer