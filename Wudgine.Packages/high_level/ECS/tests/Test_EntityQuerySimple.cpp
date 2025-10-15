#include <iostream>
#include <cassert>
#include <string>

#include "ECS/World/World.hpp"
#include "ECS/System/SystemManager.hpp"

namespace Test_EntityQuerySimple {
    // Простые компоненты для теста
    struct Position {
        float x = 0.0f, y = 0.0f;
    };

    struct Velocity {
        float x = 0.0f, y = 0.0f;
    };

    // Компонент для исключения
    struct DisabledComponent {
    };

    using _queryFilter = Filter<With<Position, Velocity>, Exclude<DisabledComponent> >;
    using _readOnlyQueryFilter = Filter<With<const Position, const Velocity> >;

    void run() {
        World world;
        ECS::EntityManager &entityManager = *world.getEntityManager();
        ECS::SystemManager &systemManager = *world.getSystemManager();

        double deltaTime = 0.16;

        auto entity = entityManager.createEntity();
        entityManager.addComponent<Position>(entity);
        auto &velocity = entityManager.addComponent<Velocity>(entity);
        velocity.x = 1;
        velocity.y = 1;

        auto view = EntityView<_queryFilter>(world.getEntityManager());

        view.Each([&](entt::entity p_entity, Position &p_pos, Velocity &p_vel) {
            p_pos.x += p_vel.x * deltaTime;
            p_pos.y += p_vel.y * deltaTime;
        });

        for (auto [entity, pos, vel]: view) {
            pos.x += vel.x * deltaTime;
            pos.y += vel.y * deltaTime;
        }

        auto readOnlyView = EntityView<_readOnlyQueryFilter>(world.getEntityManager());

        Entity entityForGetEntityRef;
        readOnlyView.Each([&](entt::entity p_entity, const Position &p_pos, const Velocity &p_vel) {
            entityForGetEntityRef = p_entity;
            // std::cout << "Position p_entity = " << EntityUtils::GetEntityId(p_entity) << ": " << p_pos.x << ", " << p_pos.y << std::endl;
        });

        auto entity2 = readOnlyView[0];
        // auto entity2 = readOnlyView.GetRef(entityForGetEntityRef);

        auto position = entity2.get<const Position>();

        constexpr float epsilon = 0.0001f;

        DEBUG::Assert(std::abs(position.x - 0.32f) < epsilon &&
                      std::abs(position.y - 0.32f) < epsilon,
                      "Test failure. position = " + std::to_string(position.x) + "," + std::to_string(position.y));
        std::cout << "\nAll EntityQuery tests passed successfully!" << std::endl;
    }
}
