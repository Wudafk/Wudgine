#pragma once

#include <functional>

#include "ECS/System/SystemManager.hpp"
#include "DI/DIContainer.hpp"
#include "ECS/World/WorldFactory.hpp"

#include "ECS/ReactiveSystemManager.hpp"
#include "ECS/Entity/EntityManager.hpp"
#include "ECS/systems/DynamicBufferSystem.hpp"

using namespace ECS;

namespace ECS {

    class World {
    private:
        std::shared_ptr<Wu::DI::DIContainer> _container;
        WorldFactory _worldFactory;
    public:
        World();

        ~World();

        std::shared_ptr<SystemManager> systemManager;
        std::shared_ptr<ReactiveSystemManager> reactiveSystemManager;
        std::shared_ptr<DynamicBufferSystem> dynamicBufferSystem;
        std::shared_ptr<EntityCommandBufferSystem> entityCommandBufferSystem;
        std::shared_ptr<EntityManager> entityManager;

        void Update(double deltaTime);

        WorldFactory &getWorldFactory();

        std::shared_ptr<EntityManager> getEntityManager();
        std::shared_ptr<SystemManager> getSystemManager();

        std::shared_ptr<Wu::DI::DIContainer> getContainer();

        SystemState createSystemState();
    };
}
