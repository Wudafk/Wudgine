#include "ECS/systems/GameLoopSystem.hpp"
// // wgecs/server/GameLoop.cpp
// #include "../../include/ECS/systems/GameLoopSystem.hpp"
#include <chrono>
#include <thread>
//
namespace ECS {
//
GameLoopSystem::GameLoopSystem(std::shared_ptr<World> p_world) : iGameLoop(), m_world(std::move(p_world)) {
    // ... constructor implementation ...
}
//
GameLoopSystem::~GameLoopSystem() {
    std::cout << "GameLoop destructor called." << std::endl;
}
//
// iGameLoop::~iGameLoop() {}

// void Core::GameLoopSystem::Update(double deltaTime) {
//     //TODO: надо запускать апдейт системам.
//     // auto& worldSystemGroup = dynamic_cast<SystemGroup&>(_world);
//     //
//     // for (const auto& system : worldSystemGroup.GetSystems()) {
//     //     auto* updatableSystem = dynamic_cast<iUpdatableSystem*>(system);
//     //     if (updatableSystem) {
//     //         updatableSystem->Update(deltaTime);
//     //     }
//     // }
//
//     auto& worldSystemGroup = _world.getSystemGroup();
//
//     Core::EntityCommandBuffer commandBuffer;
//     for (const auto& group : worldSystemGroup.GetSystemGroups()) {
//         group->Update(registry, deltaTime, commandBuffer);
//     }
//
//     // 3. Применяем все команды
//     commandBuffer.applyCommands(registry);
// }
    void GameLoopSystem::RequestQuit() {
        m_shouldQuit = true;
    }
void GameLoopSystem::Run(const std::function<void(double deltaTime)>& onUpdate) {
    _w();

    auto currentTime = std::chrono::high_resolution_clock::now();
    double lag = 0.0;

    const double TARGET_FPS = 50.0;
    const double FIXED_DELTA_TIME = 1.0 / TARGET_FPS;

    std::cout << "GameLoop running. Target FPS: " << TARGET_FPS << std::endl;

    while (!m_shouldQuit) {
        auto newTime = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> frameTimeChrono = newTime - currentTime;
        double frameTime = frameTimeChrono.count();
        currentTime = newTime;

        if (frameTime > 0.25) { // Cap frame time to prevent spirals
            frameTime = 0.25;
        }

        lag += frameTime;

        // *** ВАЖНОЕ ИЗМЕНЕНИЕ: УДАЛЕН networkInterface->pollEvents(); ***
        // Теперь опрос сетевых событий полностью делегирован сетевым системам
        // или фоновым потокам внутри ENetServerNetworkInterface,
        // которые будут работать независимо или вызываться из систем.

        while (lag >= FIXED_DELTA_TIME) {

            // // Метод для выполнения всех систем в контейнере
            // // (аналог ExecuteGroup из SystemGroupLogic)
            // virtual void Update(double delta_time) {
            //     for (const auto& system : _systems) {
            //         auto* updatableSystem = dynamic_cast<iUpdatableSystem*>(system);
            //         if (updatableSystem) {
            //             updatableSystem->Update(delta_time);
            //         }
            //     }
            // }

            m_world->Update(FIXED_DELTA_TIME);
            onUpdate(FIXED_DELTA_TIME);

            // Update(FIXED_DELTA_TIME);
            logCounter++;
            lag -= FIXED_DELTA_TIME;
        }
        // std::cout << "SERVER: Entities in ECS world << Entities:" << std::endl;

        // // Логирование (опционально)
        // if (logCounter % LOG_INTERVAL_TICKS == 0) {
        //     Core::CoreECSWorld* defaultWorld = worldManager.getWorld(2);//WorldManager::DEFAULT_WORLD_ID);
        //     if (defaultWorld) {
        //         std::cout << "SERVER: Entities in ECS world << Entities: " << defaultWorld->registry.storage<Entity>().size() << std::endl;
        //     }
        // }

        // Yield CPU to other threads/processes
        if (lag < FIXED_DELTA_TIME) {
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
}
//
}