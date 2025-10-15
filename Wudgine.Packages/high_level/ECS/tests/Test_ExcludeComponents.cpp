#pragma once

#include <iostream>

#include "ECS/System/iSystem.hpp"
#include "ECS/SystemGroup/SystemGroup.hpp"
#include "ECS/System/SystemMarkers.hpp"
#include "ECS/Entity/EntityCommandBuffer.hpp"
#include "DI/ConstructorArgs.hpp"
#include "ECS/systems/EntityCommandBufferSystem.hpp"

namespace Test_ExcludeComponents {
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

    struct DisabledComponent2 {
    };


    class TestUpdateGroup final : public ECS::SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>)

        explicit TestUpdateGroup() : SystemGroup(typeid(TestUpdateGroup), "PhysicsGroup") {
        }

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {
        }
    };

    // Новая система для теста ExcludeComponents
    class ExcludeTestSystem : public iSystem<
                Sorting<UpdateInGroup<TestUpdateGroup> >,
                Filter<
                    With<Position, Velocity>,
                    Exclude<DisabledComponent>
                >
            > {
    public:
        // Макрос для указания группы и компонентов для исключения
        // SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>, Exclude<DisabledComponent>);
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemStaten, Entity p_entity, Position &p_pos, Velocity &p_vel) {
            std::cout << "-> ExcludeTestSystem::Update(double, Entity, Position&, Velocity&) called for entity "
                    << (uint32_t) p_entity << ". This entity is not disabled." << std::endl;
        }
    };

    // Новая система для теста ExcludeComponents
    class ExcludeWithBufferTestSystem : public iSystem<
                Sorting<UpdateInGroup<TestUpdateGroup> >,
                Filter<
                    With<Position, Velocity>,
                    Exclude<DisabledComponent, DisabledComponent2>
                >
            > {
    public:
        // Макрос для указания группы и компонентов для исключения
        // SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>, Exclude<DisabledComponent, DisabledComponent2>);
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &p_systemState, Entity p_entity, Position &p_pos,
                    Velocity &p_vel) {
            std::cout <<
                    "-> ExcludeWithBufferTestSystem::Update(double, Entity, const SystemState&, Position&, Velocity&) called for entity "
                    << (uint32_t) p_entity << ". This entity is not disabled." << std::endl;
        }
    };

    int run() {
        World world;
        ECS::SystemManager &systemManager = *world.getSystemManager();
        EntityManager &entityManager = *world.getEntityManager();

        systemManager.RegisterSystem<ExcludeTestSystem>();
        systemManager.RegisterSystem<ExcludeWithBufferTestSystem>();

        // Сущность с Position и Velocity - должна быть обработана
        auto activeEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(activeEntity);
        entityManager.addComponent<Velocity>(activeEntity);
        entityManager.addComponent<DisabledComponent2>(activeEntity);

        // Сущность с Position, Velocity и DisabledComponent - НЕ должна быть обработана
        auto disabledEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(disabledEntity);
        entityManager.addComponent<Velocity>(disabledEntity);
        entityManager.addComponent<DisabledComponent>(disabledEntity);

        systemManager.SetupGroups();

        std::cout << "========================================" << std::endl;
        std::cout << "  Running ExcludeComponents System Test " << std::endl;
        std::cout << "========================================" << std::endl;

        double deltaTime = 0.016;
        world.Update(deltaTime);
        //        const auto& systemState = systemManager.createSystemState();
        //        for (const auto &group: systemManager.GetSystemGroups()) {
        //            group->Update(deltaTime, registry, systemState);
        //        }

        std::cout << "========================================" << std::endl;
        std::cout << "         Test finished." << std::endl;
        std::cout << "========================================" << std::endl;

        return 0;
    }
}

CONSTRUCTOR_ARGS(Test_ExcludeComponents::ExcludeTestSystem);
