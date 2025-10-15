#include "../../../../ECS/include/ECS/World/WorldFactory.hpp"
#include "ComponentMetaInitializer.hpp"
#include "SystemCreationInitializer.hpp"

using namespace ECS;

namespace Gameplay {
    class ModuleInitializer {
    public:
        static void InitializeModule(World& world) {
            DEBUG::Log("MyGame::InitializeGameplayModule: Registering gameplay components and systems with WorldFactory.");
            Gameplay::InitializeAllComponentMeta();
            Gameplay::InitializeAllSystemCreation(world.getWorldFactory(), world);
        }
    };
}
