#pragma once

#include <set>
#include <chrono>

#include "ECS/api/iGameLoop.hpp"
#include "../World/WorldManager.hpp"

namespace ECS {

    class GameLoopSystem : public iGameLoop {
    public:
        CONSTRUCTOR_ARGS_NEW(ECS::GameLoopSystem, ECS::World);
        GameLoopSystem(std::shared_ptr<World> world);
        ~GameLoopSystem() override;

        void Run(const std::function<void(double deltaTime)>& onUpdate);

//        void Tick(double deltaTime);
        void RequestQuit();

    private:
        std::shared_ptr<World> m_world;
        bool m_shouldQuit = false;
        long long logCounter = 0;
        const int LOG_INTERVAL_TICKS = 60;
    };

}

