#include "ECS/World/World.hpp"
#include "Debug/Debug.hpp"

namespace Test_BasicECSOperations {
    struct Position {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    // Тестирование базовых операций с сущностями и компонентами
    void run() {
        World world;
        EntityManager& entityManager = *world.getEntityManager();

        // 1. Создание сущности
        auto entity = entityManager.createEntity();
        DEBUG::Assert(entityManager.isValid(entity), "Entity was not created successfully.");

        // 2. Добавление компонента с данными
        entityManager.addComponent<Position>(entity, 1.0f, 2.0f, 3.0f);
        DEBUG::Assert(entityManager.hasComponent<Position>(entity),
                      "Position was not added to entity.");

        // 3. Получение и изменение компонента
        auto &pos = entityManager.getComponent<Position>(entity);
        DEBUG::Assert(pos.x == 1.0f, "Position's X value is incorrect.");
        pos.x = 5.0f;
        DEBUG::Assert(entityManager.getComponent<Position>(entity).x == 5.0f,
                      "Position's X value was not updated correctly.");

        // 4. Удаление компонента
        entityManager.removeComponent<Position>(entity);
        DEBUG::Assert(!entityManager.hasComponent<Position>(entity),
                      "Position was not removed from entity.");

        // 5. Уничтожение сущности
        entityManager.destroyEntity(entity);
        DEBUG::Assert(!entityManager.isValid(entity), "Entity was not destroyed successfully.");
    }
}
