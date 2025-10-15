#pragma once

#include "ECS/World.hpp"
#include "module/ComponentMetaInitializer.hpp"
#include "module/SystemCreationInitializer.hpp"

namespace Network {
    class ModuleInitializer {
    public:
        static void InitializeModule(Core::World& world) {
            std::cout <<
                    "MyGame::InitializeNetworkModule: Registering gameplay components and systems with WorldFactory."
                    << std::endl;
            Network::InitializeAllComponentMeta();
            Network::InitializeAllSystemCreation(world.getWorldFactory(), world);
        }
    };
}
