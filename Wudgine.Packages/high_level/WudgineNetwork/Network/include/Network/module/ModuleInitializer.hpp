#pragma once

#include "../../../../../ECS/include/ECS/World/World.hpp"
#include "ComponentMetaInitializer.hpp"
#include "SystemCreationInitializer.hpp"

using namespace ECS;

namespace Network {
    class ModuleInitializer {
    public:
        static void InitializeModule(World& world) {
            DEBUG::Log("Network::InitializeModule: Registering gameplay components and systems with worldId = " + std::to_string(1));

            Network::InitializeAllComponentMeta();
            Network::InitializeAllSystemCreation(world.getWorldFactory(), world);
        }
    };
}
