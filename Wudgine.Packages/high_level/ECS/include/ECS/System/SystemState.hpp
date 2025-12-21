#pragma once

#include "SystemManager.hpp"
#include "DI/DIContainer.hpp"
// #include "ECS/EntityManager.hpp"
// #include "ECS/systems/DynamicBufferSystem.hpp"
// #include "ECS/systems/EntityCommandBufferSystem.hpp"
//#include "ECS/SystemManager.hpp"
//#include "ECS/World.hpp"

namespace ECS {
    class World;
    class EntityManager;
    class DynamicBufferSystem;
    class EntityCommandBufferSystem;
}

namespace ECS {
    struct SystemState {
        size_t lastSystemVersion;
//        bool enabled;
        Wu::DI::DIContainer &container;
        // ECS::World &world;
        ECS::EntityManager &entityManager;
        ECS::DynamicBufferSystem &dynamicBufferSystem;
        ECS::EntityCommandBufferSystem &entityCommandBufferSystem;
        ECS::SystemManager &systemManager;

        std::shared_ptr<ECS::SystemManager> systemManagerPtr;
        std::shared_ptr<ECS::EntityManager> entityManagerPtr;
    };
}