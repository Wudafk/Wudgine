#include "ECS/World/WorldFactory.hpp"
#include <iostream>
#include <stdexcept>
#include <functional> // <--- ADD THIS LINE
#include "../../include/ECS/World/World.hpp"
#include "../../include/ECS/System/SystemManager.hpp"

namespace ECS {

WorldFactory::WorldFactory() {
    //initializeMockConfigurations();
    std::cout << "Core::WorldFactory initialized (base)." << std::endl;
}

// Удаляем метод registerComponentSerializerCreator
// void WorldFactory::registerComponentSerializerCreator(const std::string& name, std::function<std::unique_ptr<IComponentSerializer>()> creator_func) {
//     if (componentSerializerCreators.count(name)) {
//         std::cerr << "WARNING (Core::WorldFactory): Component serializer creator for '" << name << "' already registered. Overwriting." << std::endl;
//     }
//     componentSerializerCreators[name] = std::move(creator_func);
// }


// void WorldFactory::registerSystemCreator(const std::string& name, std::function<Core::iBaseSystem*()> creator_func) {
//     if (systemCreators.count(name)) {
//         std::cerr << "WARNING (Core::WorldFactory): System creator for '" << name << "' already registered. Overwriting." << std::endl;
//     }
//     systemCreators[name] = std::move(creator_func);
// }

/*

    void WorldFactory::initializeMockConfigurations() {
        // ... (конфигурации мира, остаются без изменений) ...
        WorldConfiguration defaultConfig;
        defaultConfig.name = "DefaultGameWorld";
        defaultConfig.components_to_register.push_back({"PositionComponent"});
        defaultConfig.components_to_register.push_back({"HealthComponent"});
        defaultConfig.components_to_register.push_back({"RotationComponent"});
        defaultConfig.components_to_register.push_back({"VelocityComponent"});
        defaultConfig.components_to_register.push_back({"NameComponent"});
        defaultConfig.components_to_register.push_back({"PlayerControlled"});
        defaultConfig.components_to_register.push_back({"GodotNodeRefComponent"});
        defaultConfig.systems.push_back({"MovementSystem"});
        defaultConfig.systems.push_back({"PhysicsSystem"});
        mockWorldConfigurations[defaultConfig.name] = defaultConfig;

        // Конфигурация для "LobbyWorld" - только базовые элементы
        WorldConfiguration lobbyConfig;
        lobbyConfig.name = "LobbyWorld";
        lobbyConfig.components_to_register.push_back({"NameComponent"});
        mockWorldConfigurations[lobbyConfig.name] = lobbyConfig;

        std::cout << "Core::WorldFactory: Initialized " << mockWorldConfigurations.size() << " mock world configurations." << std::endl;
    }
*/

WorldConfiguration WorldFactory::loadWorldConfiguration(const std::string& configName) const {
    auto it = mockWorldConfigurations.find(configName);
    if (it != mockWorldConfigurations.end()) {
        DEBUG::Info("Core::WorldFactory: Loading configuration for '" + configName + "'.");
        return it->second;
    }
    // Debug::Throw("World configuration not found: " + configName);
    // Debug::Throw() << "World configuration not found: " << configName << Debug::End;
    DEBUG::Throw("World configuration not found: " + configName);
    WorldConfiguration worldConfiguration;
    return worldConfiguration;
    // throw std::runtime_error("World configuration not found: " + configName);
}

// Удаляем метод registerSerializers()
// void WorldFactory::registerSerializers(Core::CoreECSWorld* world, const std::vector<ComponentConfig>& componentConfigs) {
//     for (const auto& compConfig : componentConfigs) {
//         auto it = componentSerializerCreators.find(compConfig.name);
//         if (it != componentSerializerCreators.end()) {
//             world->registerComponentSerializer(it->second());
//         } else {
//             std::cerr << "WARNING (Core::WorldFactory): No serializer creator registered for component: " << compConfig.name << std::endl;
//         }
//     }
// }

/*
// Новый метод для регистрации типов компонентов (если это нужно ECS)
void WorldFactory::registerComponentTypes(Core::CoreECSWorld* world, const std::vector<ComponentConfig>& componentConfigs) {
    // В зависимости от того, как у вас устроен CoreECSWorld и entt::registry,
    // возможно, вам здесь вообще ничего не нужно делать,
    // так как entt автоматически регистрирует типы при их первом использовании (emplace).
    // Но если у вас есть какая-то мета-регистрация или
    // инициализация для будущих компонентов, то это место для неё.
    for (const auto& compConfig : componentConfigs) {
        std::cout << "Core::WorldFactory: Noting component type: " << compConfig.name << std::endl;
        // world->registerComponentType(compConfig.name); // Пример вызова, если такой метод есть в CoreECSWorld
    }
}
*/

// void WorldFactory::LoadSystems(Core::World* world, const std::vector<SystemConfig>& systemConfigs) {
//     // auto* worldSystemGroup = dynamic_cast<SystemGroup*>(world);
//
//     for (const auto& sysConfig : systemConfigs) {
//         auto it = systemCreators.find(sysConfig.name);
//         if (it != systemCreators.end()) {
//             // world->addSystem(it->second().release());
//             world->AddSystem(it->second);
//         } else {
//             std::cerr << "WARNING (Core::WorldFactory): No system creator registered for system: " << sysConfig.name << std::endl;
//         }
//     }
// }

} // namespace ECS