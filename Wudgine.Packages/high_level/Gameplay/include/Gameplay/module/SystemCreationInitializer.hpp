#pragma once

#include "DI/DependencyResolver.hpp"
#include "DI/DIContainer.hpp"
#include "ECS/WorldFactory.hpp"
#include "Gameplay/systems/MovementSystem.hpp"

using namespace ECS;

namespace Gameplay {

    static void InitializeAllSystemCreation(WorldFactory &factory, World& world) {
        world.getSystemManager()->RegisterSystem<MovementSystem>();
        // RegisterSystemCreation<MovementSystem>(factory, world);
    }
}
