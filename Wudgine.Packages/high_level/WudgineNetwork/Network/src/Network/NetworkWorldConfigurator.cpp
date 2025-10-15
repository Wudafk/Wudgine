// wgecs/multiplayer/NetworkWorldFactory.cpp
#include <iostream>
#include <algorithm>

// Включаем конкретные сетевые системы
#include "Network/serializers/NetworkPositionComponentSerializer.hpp"
#include "Network/NetworkWorldReplicator.hpp"
#include "Network/systems/NetworkReceiveSystem.hpp"
#include "Network/systems/NetworkSendSystem.hpp"
#include "Network/NetworkWorldConfigurator.hpp"

// Включаем конкретные сетевые сериализаторы (для их регистрации в фабрике)
//#src "Gameplay/component_serializers/NetworkPositionComponentSerializer.hpp"
//#src "Gameplay/component_serializers/NetworkHealthComponentSerializer.hpp"
//#src "Gameplay/component_serializers/NetworkReplicatedComponentSerializer.hpp"

namespace Network {

// --- ИЗМЕНЕНО: Конструктор теперь принимает NetworkComponentTypeRegistry& и ENetServerNetworkInterface* ---
NetworkWorldConfigurator::NetworkWorldConfigurator() {
    //if (!networkInterface) {
    //     throw std::runtime_error("NetworkWorldFactory requires a valid ENetServerNetworkInterface pointer.");
    //}
    //initializeMockMultiplayerSpecifics();
    std::cout << "Network::NetworkWorldFactory initialized." << std::endl;
}

/*
void NetworkWorldFactory::initializeMockMultiplayerSpecifics() {
    // ... (без изменений в mockMultiplayerComponents, mockMultiplayerSystems) ...
    mockMultiplayerComponents["DefaultGameWorld"].push_back({"PositionComponent"});
    mockMultiplayerComponents["DefaultGameWorld"].push_back({"HealthComponent"});
    mockMultiplayerComponents["DefaultGameWorld"].push_back({"NetworkReplicated"});

    mockMultiplayerSystems["DefaultGameWorld"].push_back({"NetworkReceiveSystem"});
    mockMultiplayerSystems["DefaultGameWorld"].push_back({"NetworkSendSystem"});

    mockMultiplayerComponents["LobbyWorld"].push_back({"NameComponent"});
    mockMultiplayerComponents["LobbyWorld"].push_back({"NetworkReplicated"});

    mockMultiplayerSystems["LobbyWorld"].push_back({"NetworkReceiveSystem"});
    mockMultiplayerSystems["LobbyWorld"].push_back({"NetworkSendSystem"});

    // --- РЕГИСТРАЦИЯ ФУНКЦИЙ-СОЗДАТЕЛЕЙ СЕТЕВЫХ СЕРИАЛИЗАТОРОВ ---
    registerNetworkComponentSerializerCreator<Gameplay::PositionComponent>([]() {
        return std::make_unique<Network::NetworkPositionComponentSerializer>();
    });
    registerNetworkComponentSerializerCreator("HealthComponent", []() {
        return std::make_unique<MyGame::NetworkHealthComponentSerializer>();
    });
    registerNetworkComponentSerializerCreator("NetworkReplicated", []() {
        return std::make_unique<MyGame::NetworkReplicatedComponentSerializer>();
    });

    std::cout << "Network::NetworkWorldFactory: Initialized mock multiplayer specific configurations and registered network serializer creators." << std::endl;
}
*/

/*
Core::WorldConfiguration NetworkWorldFactory::loadWorldConfiguration(const std::string& configName) const {
    Core::WorldConfiguration config = Core::WorldFactory::loadWorldConfiguration(configName);

    auto it_comp = mockMultiplayerComponents.find(configName);
    if (it_comp != mockMultiplayerComponents.end()) {
        config.components_to_register.insert(config.components_to_register.end(), it_comp->second.begin(), it_comp->second.end());
    }

    auto it_sys = mockMultiplayerSystems.find(configName);
    if (it_sys != mockMultiplayerSystems.end()) {
        config.systems.insert(config.systems.end(), it_sys->second.begin(), it_sys->second.end());
    }
    return config;
}
*/



// Переопределяем addSystems:
// Здесь мы создаем системы и ВНЕДРЯЕМ в них необходимые зависимости.
void NetworkWorldConfigurator::Setup(World& world) {
    auto container = world.getContainer();

    // --- СОЗДАНИЕ И РЕГИСТРАЦИЯ NetworkWorldReplicator КАК КОНТЕКСТНОГО ОБЪЕКТА ---
    // Это делается ПЕРЕД вызовом базовой фабрики, так как NetworkSendSystem
    // может зависеть от него (получая его из контекста мира).
    std::vector<iNetworkComponentSerializer*> replicatorSerializers;
    // Собираем все инстанцированные сериализаторы для NetworkWorldReplicator.
    // Перебираем зарегистрированные создатели и получаем инстансы.
    for (const auto& pair : networkComponentSerializerCreators) {
        iNetworkComponentSerializer* ser = getNetworkComponentSerializer(pair.first); // pair.first теперь type_index
        if (ser) {
            replicatorSerializers.push_back(ser);
        }
    }

    container->Create<NetworkComponentTypeRegistry>();//new NetworkReceiveSystem(world, typeRegistry, networkInterface));
    auto serializerVectorPtr = std::make_shared<std::vector<iNetworkComponentSerializer*>>(std::move(replicatorSerializers));
    container->Register<std::vector<iNetworkComponentSerializer*>>(serializerVectorPtr);
    container->Create<NetworkWorldReplicator>();

    world.getSystemManager()->RegisterSystem<NetworkReceiveSystem>();//new NetworkReceiveSystem(world, typeRegistry, networkInterface));
    world.getSystemManager()->RegisterSystem<NetworkSendSystem>();//new NetworkSendSystem(world, typeRegistry, networkInterface));

    // Создаем NetworkWorldReplicator
    // auto networkWorldReplicator = std::make_unique<Network::NetworkWorldReplicator>(
    //     world,
    //     typeRegistry, // Передаем ссылку на NetworkComponentTypeRegistry
    //     replicatorSerializers);

    // Добавляем NetworkWorldReplicator в контекст мира.
    // WorldManager (или CoreECSWorld) теперь владеет этим объектом.
    // world.getContainer().registerSingleton<Network::NetworkWorldReplicator>(std::move(networkWorldReplicator));
    // -----------------------------------------------------------------------------

    // 1. Вызываем базовую реализацию для добавления Core систем.
    // Она будет использовать зарегистрированные в NetworkModuleInitializer
    // создатели систем для инстанцирования NetworkReceiveSystem и NetworkSendSystem.

}


// --- ИЗМЕНЕНО: Метод получения инстанцированного сериализатора теперь по type_index ---
iNetworkComponentSerializer* NetworkWorldConfigurator::getNetworkComponentSerializer(std::type_index typeIndex) const {
    auto it_instantiated = instantiatedNetworkSerializers.find(typeIndex);
    if (it_instantiated != instantiatedNetworkSerializers.end()) {
        return it_instantiated->second.get();
    }

    auto it_creator = networkComponentSerializerCreators.find(typeIndex);
    if (it_creator != networkComponentSerializerCreators.end()) {
        std::unique_ptr<iNetworkComponentSerializer> serializer = it_creator->second();
        iNetworkComponentSerializer* rawPtr = serializer.get();
        const_cast<NetworkWorldConfigurator*>(this)->instantiatedNetworkSerializers[typeIndex] = std::move(serializer);
        std::cout << "NetworkWorldFactory: Instantiated and cached network serializer for type_index " << typeIndex.name() << ".\n";
        return rawPtr;
    }

    std::cerr << "ERROR (NetworkWorldFactory): No network serializer found for type_index " << typeIndex.name() << ".\n";
    return nullptr;
}

} // namespace Multiplayer