#pragma once

#include "../../../../../ECS/include/ECS/World/World.hpp"
#include "ECS/WorldFactory.hpp"

using namespace ECS;

namespace Network {
    void InitializeAllSystemCreation(WorldFactory &factory, World &world);
}
