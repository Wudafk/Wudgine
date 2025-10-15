#pragma once

#include "ComponentMetaInitializer.hpp"
#include "SystemCreationInitializer.hpp"
#include "Network/ServerConfig.hpp"

using namespace ECS;

namespace Network {
    class ModuleInitializer {
    public:
        static void SetupModule(World& world, Network::ServerConfig& config) {
            DEBUG::Log("") <<
                    "Network::InitializeModule: Registering gameplay components and systems with worldId =." << 1
                    << Debug::End;

            world.getContainer().registerSingleton(config);

            Network::InitializeAllComponentMeta();
            Network::InitializeAllSystemCreation(world.getWorldFactory(), world);
        }
    };
}
