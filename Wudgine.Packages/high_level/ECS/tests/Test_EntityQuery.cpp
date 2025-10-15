#include <iostream>
#include <cassert>
#include <string>

#include "ECS/World/World.hpp"
#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemManager.hpp"
#include "ECS/groups.hpp"
#include "DI/ConstructorArgs.hpp"

#include "ECS/Entity/EntityQueryFilter.hpp"
#include "ECS/Entity/EntityView.hpp"

namespace Test_EntityQuery {

    // Простые компоненты для теста
    struct Position {
        float x = 0.0f, y = 0.0f;
    };
    struct Velocity {
        float x = 0.0f, y = 0.0f;
    };
    // Компонент для исключения
    struct DisabledComponent {};

    // Тестовая система, использующая EntityQuery
    class QueryTestSystem final : public iSystem<Filter<>, Constructor<EntityManager>> {
    public:

        // Используем макрос для указания группы, в которой должна обновляться система
        SYSTEM_DEPENDENCIES(UpdateInGroup<ECS::BeginSimulationGroup>)

        explicit QueryTestSystem(std::shared_ptr<ECS::EntityManager> p_entityManager) : m_entityManager(p_entityManager) {}

        using _queryFilter = Filter<With<Position, Velocity>, Exclude<DisabledComponent>>;

        void Update(double deltaTime, const SystemState &systemState) {
            std::cout << "Running QueryTestSystem..." << std::endl;

            ECS::EntityView<_queryFilter> entityView(systemState.entityManagerPtr);

            // 2. Итерируемся по результатам запроса
            for (auto [entity, pos, vel] : entityView) {
                // Здесь будет только сущность "activeEntity"
                pos.x += vel.x * deltaTime;
                pos.y += vel.y * deltaTime;
                std::cout << "Updated active entity " << EntityUtils::GetEntityId(entity)
                          << " to new position: (" << pos.x << ", " << pos.y << ")" << std::endl;
            }
        }
    private:
        std::shared_ptr<ECS::EntityManager> m_entityManager;
    };


    void run() {
        World world;
        ECS::EntityManager& entityManager = *world.getEntityManager();
        ECS::SystemManager& systemManager = *world.getSystemManager();

        // Создаем сущности для теста

        // 1. Сущность с Position и Velocity (ДОЛЖНА быть обработана)
        auto activeEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(activeEntity);
        entityManager.addComponent<Velocity>(activeEntity);
        // ✅ ДОБАВЬТЕ ЭТИ СТРОКИ
        auto &activeVel = entityManager.getComponent<Velocity>(activeEntity);
        activeVel.x = 10.0f;
        activeVel.y = 5.0f;

        // 2. Сущность с Position, Velocity и DisabledComponent (НЕ ДОЛЖНА быть обработана)
        auto disabledEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(disabledEntity);
        activeVel = entityManager.addComponent<Velocity>(disabledEntity);
        activeVel.x = 10.0f;
        activeVel.y = 5.0f;
        entityManager.addComponent<DisabledComponent>(disabledEntity);

        // 3. Сущность только с Position (НЕ ДОЛЖНА быть обработана)
        auto positionOnlyEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(positionOnlyEntity);

        // Регистрируем нашу тестовую систему
        systemManager.RegisterSystem<QueryTestSystem>();
        systemManager.SetupGroups();

        std::cout << "Starting update cycle..." << std::endl;
        world.Update(0.016);
        std::cout << "Update cycle finished." << std::endl;

        // Проверяем, что только одна сущность была обновлена (активная)
        auto& pos = entityManager.getComponent<Position>(activeEntity);
        assert(pos.x > 0.0f && "Active entity's position was not updated.");

        // Проверяем, что сущности с DisabledComponent не были обновлены
        auto& disabledPos = entityManager.getComponent<Position>(disabledEntity);
        assert(disabledPos.x == 0.0f && "Disabled entity was updated by mistake.");

        std::cout << "\nAll EntityQuery tests passed successfully!" << std::endl;
    }

}

CONSTRUCTOR_ARGS(Test_EntityQuery::QueryTestSystem, ECS::EntityManager);
