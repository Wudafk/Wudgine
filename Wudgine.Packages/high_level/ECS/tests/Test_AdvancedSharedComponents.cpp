#pragma once

#include <iostream>
#include <cassert>
#include <string>

#include "entt/entt.hpp"

#include "ECS/World/World.hpp"
#include "ECS/SharedComponentManager.hpp"
#include "ECS/api/iSharedComponentData.hpp"

namespace Test_AdvancedSharedComponents {

    // Тестовый компонент 1
    struct TestSharedComponentA : public ECS::iSharedComponentData {
        std::string value;

        TestSharedComponentA(const std::string& p_value) : value(p_value) {}
        size_t getHash() const override { return std::hash<std::string>{}(value); }
        bool operator==(const iSharedComponentData& other) const override {
            if (const auto* otherComponent = dynamic_cast<const TestSharedComponentA*>(&other)) {
                return value == otherComponent->value;
            }
            return false;
        }
    };

    // Тестовый компонент 2
    struct TestSharedComponentB : public ECS::iSharedComponentData {
        int value;

        TestSharedComponentB(int p_value) : value(p_value) {}
        size_t getHash() const override { return std::hash<int>{}(value); }
        bool operator==(const iSharedComponentData& other) const override {
            if (const auto* otherComponent = dynamic_cast<const TestSharedComponentB*>(&other)) {
                return value == otherComponent->value;
            }
            return false;
        }
    };

    // Вспомогательная функция для тестирования
    void do_test(const std::string& p_testName, std::function<void()> p_testFunc) {
        std::cout << "Running test: " << p_testName << "..." << std::endl;
        p_testFunc();
        std::cout << "Test '" << p_testName << "' passed!" << std::endl;
    }

    int run() {
        ECS::World world;

        // --- Тест 1: Удаление компонента до уничтожения сущности ---
        do_test("Remove shared component manually before entity destruction", [&]() {
            auto& systemManager = *world.getEntityManager();
            Entity entity = systemManager.createEntity();

            // Создаем экземпляр компонента с данными
            TestSharedComponentA component_data("Component to remove");

            // Добавляем компонент, используя данные
            size_t hash = systemManager.addComponent<TestSharedComponentA>(entity, "Component to remove");

            // Проверяем, что компонент добавлен и refCount = 1
            // Примечание: Для этого теста нам нужен доступ к внутренностям SharedComponentManager
            const auto& manager = systemManager.getSharedComponentManager();
            assert(manager._sharedComponents.at(hash).p_refCount == 1);

            // Удаляем компонент вручную
            systemManager.removeComponent<TestSharedComponentA>(entity);

            // Проверяем, что компонент-хеш удалён с сущности
            // используем GetSharedComponentData, передавая данные
            assert(systemManager.getSharedComponentData<TestSharedComponentA>(entity, component_data) == nullptr);

            // Проверяем, что компонент полностью удалён из менеджера
            assert(manager._sharedComponents.find(hash) == manager._sharedComponents.end());
        });


        // --- Тест 2: Добавление разных типов разделяемых компонентов ---
        do_test("Add different types of shared components", [&]() {
            auto& systemManager = *world.getEntityManager();

            Entity entityA = systemManager.createEntity();
            Entity entityB = systemManager.createEntity();

            // Создаем экземпляры компонентов с данными
            TestSharedComponentA componentDataA("String value");
            TestSharedComponentB componentDataB(123);

            // Добавляем компоненты к сущностям
            systemManager.addComponent<TestSharedComponentA>(entityA, componentDataA);
            systemManager.addComponent<TestSharedComponentB>(entityB, componentDataB);

            // Проверяем, что компоненты существуют и имеют правильные данные
            assert(systemManager.getSharedComponentData<TestSharedComponentA>(entityA, componentDataA) != nullptr);
            assert(systemManager.getSharedComponentData<TestSharedComponentB>(entityB, componentDataB) != nullptr);

            systemManager.destroyEntity(entityA);
            systemManager.destroyEntity(entityB);
        });

        // --- Тест 3: Повторное добавление компонента после удаления ---
        do_test("Re-adding a shared component after removal", [&]() {
            auto& systemManager = *world.getEntityManager();

            Entity entity = world.entityManager->createEntity();

            // Создаем экземпляр компонента с данными
            TestSharedComponentA componentData("Temporary value");

            // Добавляем компонент к сущности.
            // addComponent теперь не возвращает хеш.
            systemManager.addComponent<TestSharedComponentA>(entity, "Temporary value");

            // Проверяем, что компонент был добавлен
            assert(systemManager.getSharedComponentData<TestSharedComponentA>(entity, componentData) != nullptr);

            // Удаляем компонент
            systemManager.removeComponent<TestSharedComponentA>(entity);

            // Проверяем, что компонент действительно удалён
            assert(systemManager.getSharedComponentData<TestSharedComponentA>(entity, componentData) == nullptr);

            // Повторно добавляем тот же компонент
            systemManager.addComponent<TestSharedComponentA>(entity, "Temporary value");

            // Проверяем, что компонент снова добавлен
            assert(systemManager.getSharedComponentData<TestSharedComponentA>(entity, componentData) != nullptr);

            // Уничтожаем сущность в конце теста
            systemManager.destroyEntity(entity);
        });

        std::cout << "\nAll advanced tests passed successfully!" << std::endl;

        return 0;
    }
}