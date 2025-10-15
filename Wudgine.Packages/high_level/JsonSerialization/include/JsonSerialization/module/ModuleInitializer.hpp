#pragma once

#include "ComponentMetaInitializer.hpp"
#include "SystemCreationInitializer.hpp"
#include "Debug/Debug.hpp"

using namespace ECS;

namespace JsonSerialization {
    class ModuleInitializer {
    public:
        static void InitializeModule(World& world) {
            DEBUG::Log("JsonSerialization::InitializeModule: Registering gameplay components and systems with worldId = " + std::to_string(1));

            JsonSerialization::InitializeAllComponentMeta(world.getWorldFactory(), world);
            JsonSerialization::InitializeAllSystemCreation();
            DEBUG::Log("2 JsonSerialization::InitializeModule: Registering gameplay components and systems with worldId = " + std::to_string(1));

        }
    };
}
