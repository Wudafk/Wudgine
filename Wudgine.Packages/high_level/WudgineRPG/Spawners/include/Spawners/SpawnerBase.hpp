//Spawners/SpawnerBase.hpp
#pragma once

#include "api/iSpawner.hpp"

namespace Spawners {
    class SpawnerBase : public iSpawner {
    public:
        SpawnerBase();
        ~SpawnerBase();
    };
}
