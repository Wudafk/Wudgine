#include <iostream>

#include "../../../ECS/include/ECS/World/World.hpp"

#include "Wudgine.Engine/Engine.hpp"

#include "Network/NetworkWorldConfigurator.hpp"
#include "../../../ECS/include/ECS/World/WorldManager.hpp"
#include "Network/ENetServerNetworkInterface.hpp"
#include "Network/NetworkComponentTypeRegistry.hpp"

using namespace Wudgine::Engine;

    Engine::Engine() {
        std::cout << "Engine::Engine created. WorldManager initialized." << std::endl;
        m_worldManager = std::make_shared<WorldManager>();
    }

    Engine::~Engine() {
        std::cout << "Engine::Engine destroyed." << std::endl;
    }

    void Engine::Initialize() {}

    WorldFactory& Engine::SetupLikeSingleWorld(WorldId worldId) {
        auto world = m_worldManager->getWorld(worldId);
        auto& worldFactory = world->getWorldFactory();

        //TODO: Сделать в регистрации библиотек теги/метки, по которым можно определять
        // в какой тип и в какую категорию мира она добавляется
        // могут быть типы и категории, пока примерно навскидку такие: client,server,runtime,editor
        // пока не понятно что типы а что категории.

        // ModuleInitializer::InitializeModule(*world); // Pass by reference
        // Gameplay::ModuleInitializer::InitializeModule(*world); // Pass by reference
        // JsonSerialization::ModuleInitializer::InitializeModule(*world);

        return worldFactory;
    }

    WorldFactory& Engine::SetupLikeMultiplayerWorld(WorldId worldId, const Network::ServerConfig& config) {
        // 1. Создаем мир (WorldFactory)
        WorldFactory& worldFactory = this->SetupLikeSingleWorld(worldId);
        auto world = m_worldManager->getWorld(worldId);

        //TODO: !!!  типы а что категории. смотреть todo выше
        // Network::ModuleInitializer::InitializeModule(*world); // Pass by reference

        // 2. Настраиваем DI-контейнер мира
        auto container = world->getContainer();

        // Регистрируем ServerConfig как синглтон, чтобы его могли получить другие объекты
        container->Register<Network::ServerConfig>(
            std::make_shared<Network::ServerConfig>(config)
        );

        // Создаем и регистрируем сетевой интерфейс.
        // Именно здесь мы определяем, что мы будем использовать ENet.
        auto networkInterface = std::make_shared<Network::ENetServerNetworkInterface>(config);
        container->Register<Network::iServerNetworkInterface>(networkInterface);

        // 3. Вызываем конфигуратор для настройки мира.
        // Конфигуратор просто добавит системы, а DI-контейнер сделает всю работу.
        Network::NetworkWorldConfigurator configurator;
        configurator.Setup(*world);


        return worldFactory;


        // ===== old
        // WorldFactory& worldFactory = this->SetupLikeSingleWorld(worldId);
        //
        // auto* world = _worldManager.getWorld(worldId);
        //
        // Network::ServerConfig config(8844, 32);
        //
        // Network::ModuleInitializer::InitializeModule(*world, config); // Pass by reference

        // Network::ENetServerNetworkInterface networkInterface(8484, 32);
        // Network::NetworkComponentTypeRegistry componentTypeRegistry;
        // Network::NetworkWorldConfigurator networkWorldConfigurator(componentTypeRegistry, networkInterface);
        // networkWorldConfigurator.Setup(*world);
    }
