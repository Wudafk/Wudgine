#include <iostream>
#include <thread>
#include <chrono>
#include <entt/entt.hpp>
#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemDependencyTraits.hpp"
#include "ECS/System/SystemManager.hpp"
#include "ECS/SystemGroup/SystemGroup.hpp" // Теперь используем SystemGroup
#include "ECS/World/World.hpp" // Теперь используем SystemGroup
#include "DI/ConstructorArgs.hpp"
#include "DI/DIContainer.hpp"
//#include "Jolt/Math/Quat.h"
//#include "Jolt/Math/Vec3.h"
#include <Jolt/Jolt.h>
#include <Jolt/Physics/PhysicsSystem.h>

#include "ECS/api/iComponent.hpp"

namespace Test_PhysicsVelocitySystem {
    struct Position : iComponent<Position, ID(Test_PhysicsVelocitySystem, Position)> {
        float x = 0.0f;
        float y = 0.0f;

        Position(float p_x, float p_y) : x(p_x), y(p_y) {}

        Position() : iComponent() {};

    };

    struct Velocity : iComponent<Velocity, ID(Test_PhysicsVelocitySystem, Velocity)> {
        float x = 0.0f;
        float y = 0.0f;

        Velocity(float p_x, float p_y) : x(p_x), y(p_y) {}

        Velocity() : iComponent() {};

    };

    // Объявляем одну группу для тестирования
    class PhysicsUpdateSystemGroup final : public iSystemGroup<
        Sorting<UpdateInGroup<BeginSimulationGroup>>
    > {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>)

        explicit PhysicsUpdateSystemGroup() : iSystemGroup(typeid(PhysicsUpdateSystemGroup), "PhysicsUpdateSystemGroup") {}
    };

class PhysicsSystem final : public ECS::iSystem<
        Filter<With<Position, Velocity>>,
        Sorting<UpdateInGroup<PhysicsUpdateSystemGroup>>
    > {
    public:
        PhysicsSystem() {
//            JPH::RegisterDefaultAllocator();
        }

        SYSTEM_DEPENDENCIES(UpdateInGroup<PhysicsUpdateSystemGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos, Velocity &vel) {
            pos.x += vel.x * static_cast<float>(deltaTime);
            pos.y += vel.y * static_cast<float>(deltaTime);
            std::cout << "PhysicsSystem: Updated entity " << static_cast<uint32_t>(entity)
                      << " to (" << pos.x << ", " << pos.y << ")" << std::endl;
        }
    };

    void run() {
        World world;
        EntityManager& entityManager = *world.getEntityManager();
        ECS::SystemManager &systemManager = *world.getSystemManager();

        auto entity1 = entityManager.createEntity();
        entityManager.addComponent<Position>(entity1, 0.0f, 0.0f);
        entityManager.addComponent<Velocity>(entity1, 1.0f, 0.5f);

        auto entity2 = entityManager.createEntity();
        entityManager.addComponent<Position>(entity2, 10.0f, -5.0f);
        entityManager.addComponent<Velocity>(entity2, 0.2f, 1.2f);

        systemManager.RegisterSystem<PhysicsUpdateSystemGroup>();
        systemManager.RegisterSystem<PhysicsSystem>();

        systemManager.SetupGroups();

        double deltaTime = 0.016;
        int updateCount = 0;

//        const auto& systemState = systemManager.createSystemState();

        std::cout << "Starting game loop..." << std::endl;
        while (updateCount < 2) {
            std::cout << "---------------------------------" << std::endl;
            std::cout << "Frame " << updateCount + 1 << std::endl;

            world.Update(deltaTime);

            std::this_thread::sleep_for(std::chrono::milliseconds(100));
            updateCount++;
        }

        std::cout << "Game loop finished." << std::endl;

        std::cout << systemManager.getRootGroup()->HierarchyToString() << std::endl;
    }
}
CONSTRUCTOR_ARGS(Test_PhysicsVelocitySystem::PhysicsSystem);
