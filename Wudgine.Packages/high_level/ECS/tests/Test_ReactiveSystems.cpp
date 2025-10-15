#pragma once

#include <iostream>
#include <cassert>
#include <string>
#include <functional>
#include <sstream> // Для проверки вывода в консоль

#include "entt/entt.hpp"

#include "ECS/World/World.hpp"
#include "ECS/ReactiveSystemManager.hpp"
#include "ECS/api/iReactiveSystem.hpp"

namespace Test_ReactiveSystems {

    // Вспомогательная функция для тестирования
    void do_test(const std::string& p_testName, std::function<void()> p_testFunc) {
        std::cout << "Running test: " << p_testName << "..." << std::endl;
        p_testFunc();
        std::cout << "Test '" << p_testName << "' passed!" << std::endl;
    }

    // Компонент 1
    struct PositionComponent {
        float x, y;
    };

    // Компонент 2
    struct VelocityComponent {
        float x, y;
    };

    // Реактивная система для PositionComponent
    class PositionSystem : public ECS::iReactiveSystem<Constructor<EntityManager>> {
    public:
        // Передаем stringstream для логирования
        explicit PositionSystem(std::shared_ptr<EntityManager> entityManager, std::stringstream& ss) : logStream(ss) {}

        void subscribe(entt::registry& registry) override {
            registry.on_construct<PositionComponent>()
                    .connect<&PositionSystem::onConstruct>(*this);
            registry.on_destroy<PositionComponent>()
                    .connect<&PositionSystem::onDestroy>(*this);
        }

    private:
        void onConstruct(entt::registry& registry, Entity entity) {
            logStream << "PositionSystem: PositionComponent added to entity " << static_cast<uint32_t>(entity) << std::endl;
        }

        void onDestroy(entt::registry& registry, Entity entity) {
            logStream << "PositionSystem: PositionComponent removed from entity " << static_cast<uint32_t>(entity) << std::endl;
        }

        std::stringstream& logStream;
    };


    // Реактивная система для VelocityComponent
    class VelocitySystem : public ECS::iReactiveSystem<Constructor<EntityManager>> {
    public:
        explicit VelocitySystem(std::shared_ptr<EntityManager> qwe, std::stringstream& ss) : logStream(ss) {}

        void subscribe(entt::registry& registry) override {
            registry.on_construct<VelocityComponent>()
                    .connect<&VelocitySystem::onConstruct>(*this);
        }

    private:
        void onConstruct(entt::registry& registry, Entity entity) {
            logStream << "VelocitySystem: VelocityComponent added to entity " << static_cast<uint32_t>(entity) << std::endl;
        }

        std::stringstream& logStream;
    };


    int run() {
        World world;
        EntityManager& entityManager = *world.getEntityManager();
        
        std::stringstream testOutput;

        do_test("Reactive systems subscribe and react to component addition", [&]() {
            // Создаем системы, передавая им поток для вывода
        std::stringstream& testOutput2 = testOutput;

            auto positionSystem = world.reactiveSystemManager->addSystem<PositionSystem>(testOutput);
            auto velocitySystem = world.reactiveSystemManager->addSystem<VelocitySystem>(testOutput);

            Entity entity1 = entityManager.createEntity();
            Entity entity2 = entityManager.createEntity();

            // Добавляем компоненты. Это должно вызвать события.
            entityManager.addComponent<PositionComponent>(entity1, 0.0f, 0.0f);
            entityManager.addComponent<VelocityComponent>(entity2, 1.0f, 1.0f);

            // Проверяем, что лог содержит ожидаемые сообщения
            std::string expectedOutput =
                    "PositionSystem: PositionComponent added to entity " + std::to_string(static_cast<uint32_t>(entity1)) + "\n" +
                    "VelocitySystem: VelocityComponent added to entity " + std::to_string(static_cast<uint32_t>(entity2)) + "\n";
//
            assert(testOutput.str() == expectedOutput);
        });

        testOutput.str(""); // Очищаем поток для следующего теста
        testOutput.clear();

        do_test("Reactive systems react to component removal", [&]() {
            Entity entity1 = entityManager.createEntity();
            entityManager.addComponent<PositionComponent>(entity1, 0.0f, 0.0f);

            // Удаляем компонент. Это должно вызвать событие onDestroy в PositionSystem.
            entityManager.removeComponent<PositionComponent>(entity1);

            std::string expectedOutput =
                    "PositionSystem: PositionComponent added to entity " + std::to_string(static_cast<uint32_t>(entity1)) + "\n" +
                    "PositionSystem: PositionComponent removed from entity " + std::to_string(static_cast<uint32_t>(entity1)) + "\n";

            assert(testOutput.str() == expectedOutput);
        });

        std::cout << "\nAll tests passed successfully!" << std::endl;

        return 0;
    }
}

    // CONSTRUCTOR_ARGS(Test_ReactiveSystems::PositionSystem, ECS::EntityManager);
    CONSTRUCTOR_ARGS(Test_ReactiveSystems::VelocitySystem, ECS::EntityManager);
