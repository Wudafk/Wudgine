#pragma once

#include <iostream>
#include <cassert>

#include "ECS/World/World.hpp"
#include "ECS/SharedComponentManager.hpp"
#include "ECS/api/iSharedComponentData.hpp" // Включаем наш тестовый компонент


namespace Test_SharedComponentInEntity {


    // Тестовый компонент
    struct TestSharedComponent : public ECS::iSharedComponentData {
        std::string value;

        TestSharedComponent(const std::string &p_value) : value(p_value) {}

        size_t getHash() const override { return std::hash<std::string>{}(value); }

        bool operator==(const iSharedComponentData &other) const override {
            if (const auto *otherComponent = dynamic_cast<const TestSharedComponent *>(&other)) {
                return value == otherComponent->value;
            }
            return false;
        }
    };

    // Тестовый компонент, который не является разделяемым, для демонстрации
    struct NonSharedComponent {
        int id;
    };


    // Вспомогательная функция для тестирования
    void do_test(const std::string &p_testName, std::function<void()> p_testFunc) {
        std::cout << "Running test: " << p_testName << "..." << std::endl;
        p_testFunc();
        std::cout << "Test '" << p_testName << "' passed!" << std::endl;
    }

    int run() {
        World world;
        EntityManager& entityManager = *world.getEntityManager();

        // --- Тест 1: Добавление SharedComponent на две сущности ---
        do_test("Add shared component to two entities", [&]() {
            Entity entity1 = entityManager.createEntity();
            Entity entity2 = entityManager.createEntity();

            size_t hash1 = entityManager.addComponent<TestSharedComponent>(entity1, "Test Value");
            size_t hash2 = entityManager.addComponent<TestSharedComponent>(entity2, "Test Value");

            // Хеши должны быть одинаковыми, так как компонент один и тот же
            assert(hash1 == hash2);

            // Проверяем, что в менеджере есть один компонент со счетчиком 2
            const auto &manager = entityManager.getSharedComponentManager();
            assert(manager._sharedComponents.at(hash1).p_refCount == 2);
        });

        // --- Тест 2: Удаление одной сущности и проверка refCount ---
        do_test("Destroy one entity and check refCount", [&]() {
            World localWorld;
            EntityManager& localEntityManager = *localWorld.getEntityManager();

            Entity entity1 = localEntityManager.createEntity();
            Entity entity2 = localEntityManager.createEntity();

            size_t hash = localEntityManager.addComponent<TestSharedComponent>(entity1, "Another Value");
            localEntityManager.addComponent<TestSharedComponent>(entity2, "Another Value");

            localEntityManager.destroyEntity(entity1); // Это должно вызвать удаление компонента и декремент refCount

            const auto &manager = localEntityManager.getSharedComponentManager();
            // Счётчик должен уменьшиться до 1
            assert(manager._sharedComponents.at(hash).p_refCount == 1);
        });

        // --- Тест 3: Удаление обеих сущностей и проверка полного удаления компонента ---
        do_test("Destroy both entities and check for full removal", [&]() {
            World localWorld;
            EntityManager& localEntityManager = *localWorld.getEntityManager();

            Entity entity1 = localEntityManager.createEntity();
            Entity entity2 = localEntityManager.createEntity();

            size_t hash = localEntityManager.addComponent<TestSharedComponent>(entity1, "Final Value");
            localEntityManager.addComponent<TestSharedComponent>(entity2, "Final Value");

            localEntityManager.destroyEntity(entity1);
            localEntityManager.destroyEntity(entity2);

            const auto &manager = localEntityManager.getSharedComponentManager();
            // Мапа должна быть пустой
            assert(manager._sharedComponents.find(hash) == manager._sharedComponents.end());
        });

        std::cout << "\nAll tests passed successfully!" << std::endl;

        return 0;
    }
}
//CONSTRUCTOR_ARGS(Test_ExcludeComponents::ExcludeTestSystem);