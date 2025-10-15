#include <iostream>
#include <memory>
#include <vector>

// Предполагаем, что эти заголовочные файлы существуют
#include "../../Gameplay/include/Gameplay/components/Rotation.hpp"
#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemManager.hpp"
#include "ECS/SystemGroup/SystemGroup.hpp"
#include "DI/ConstructorArgs.hpp"

namespace Test_SystemMethodResolver {
    // Простые компоненты для теста
    struct Position {
        float x = 0.0f, y = 0.0f;
    };
    struct Velocity {
        float x = 0.0f, y = 0.0f;
    };
    // Компоненты-теги (пустые структуры)
    struct FirstTag {
    };
    struct SecondTag {
    };
    struct ThirdTag {
    };

    // Объявляем одну группу для тестирования
    class TestUpdateGroup final : public ECS::SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>)

        explicit TestUpdateGroup() : SystemGroup(typeid(TestUpdateGroup), "TestUpdateGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

    // =========================================================
    // Тестовые системы для каждой сигнатуры
    // =========================================================

    // 1. Система с сигнатурой Update(double)
    class SimpleSystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime) {
            std::cout << "-> SimpleSystem::Update(double) called." << std::endl;
        }
    };

    // 2. Система с сигнатурой Update(double, Entity)
    class EntityOnlySystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity) {
            std::cout << "-> EntityOnlySystem::Update(double, Entity) called for entity " << (uint32_t) entity
                      << std::endl;
        }
    };

    // 3. Система с сигнатурой Update(double, Component&)
    class PositionSystem : public iSystem<Filter<With<Position>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos) {
            std::cout << "-> PositionSystem::Update(double, Position&) called." << std::endl;
        }
    };

    // 4. Система с сигнатурой Update(double, Entity, Component&)
    class EntityAndPositionSystem : public iSystem<
        Sorting<
            UpdateInGroup<TestUpdateGroup>
        >,
        Fps<30>,
        Filter<
            With<Position>
        >
    > {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos) {
            std::cout << "-> EntityAndPositionSystem::Update(double, Entity, Position&) called for entity "
                      << (uint32_t) entity << std::endl;
        }
    };

    // 4. Система с сигнатурой Update(double, Entity, Component&)
    class EntityAndBufferAndPositionSystem : public iSystem<Filter<With<Position>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos) {
            std::cout << "-> EntityAndPositionSystem::Update(double, Entity, Position&) called for entity "
                      << (uint32_t) entity << std::endl;
        }
    };

    // 5. Система с сигнатурой Update(double, Components...)
    class PositionVelocitySystem : public iSystem<Filter<With<Position, Velocity>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos, Velocity &vel) {
            std::cout << "-> PositionVelocitySystem::Update(double, Position&, Velocity&) called." << std::endl;
        }
    };

    // 6. Система с сигнатурой Update(double, Entity, Components...)
    class EntityPositionVelocitySystem : public iSystem<Filter<With<Position, Velocity>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos, Velocity &vel) {
            std::cout
                    << "-> EntityPositionVelocitySystem::Update(double, Entity, Position&, Velocity&) called for entity "
                    << (uint32_t) entity << std::endl;
        }
    };

    // 6. Система с сигнатурой Update(double, Entity, Components...)
    class EntityAndBufferPositionVelocitySystem : public iSystem<Filter<With<Position, Velocity>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos,
                    Velocity &vel) {
            std::cout
                    << "-> EntityPositionVelocitySystem::Update(double, Entity, Position&, Velocity&) called for entity "
                    << (uint32_t) entity << std::endl;
        }
    };

    // =========================================================
    // Тестовые системы, использующие компоненты-теги
    // =========================================================

    // 7. Система с тегом и сигнатурой Update(double, Entity, Component&)
    // Наследуется от iBaseSystem<FirstTag>
    class TaggedSystemWithEntity : public iSystem<Filter<With<Position>, Tag<FirstTag>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos) {
            std::cout
                    << "-> TaggedSystemWithEntity::Update(double, Entity, Position&) with FirstTag called for entity "
                    << (uint32_t) entity << std::endl;
        }
    };

    // 8. Система с тегом и сигнатурой Update(double, Components...)
    // Наследуется от iBaseSystem<SecondTag>
    class TaggedSystemWithoutEntity : public iSystem<Filter<With<Position, Velocity>, Tag<SecondTag>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos, Velocity &vel) {
            std::cout << "-> TaggedSystemWithoutEntity::Update(double, Position&, Velocity&) with SecondTag called."
                      << std::endl;
        }
    };

    // 9. Система с двумя тегами
    // Наследуется от iBaseSystem<FirstTag, SecondTag>
    class MultiTaggedSystem : public iSystem<Filter<With<Position>, Tag<FirstTag, SecondTag>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState &systemState, Entity entity, Position &pos) {
            std::cout
                    << "-> MultiTaggedSystem::Update(double, Entity, Position&) with FirstTag and SecondTag called."
                    << std::endl;
        }
    };

    // 10. Система только с тегом
    class OnlyTagSystem : public iSystem<Filter<Tag<ThirdTag>>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestUpdateGroup>);

        void Update(double deltaTime, const SystemState& systemState, Entity entity) {
            std::cout << "-> OnlyTagSystem::Update(double, Entity) with ThirdTag called." << std::endl;
        }
    };

    int run() {
        ECS::World world;
        EntityManager& entityManager = *world.getEntityManager();
        ECS::SystemManager &systemManager = *world.getSystemManager();


        systemManager.RegisterSystem<TestUpdateGroup>();

        systemManager.RegisterSystem<SimpleSystem>();
        systemManager.RegisterSystem<EntityOnlySystem>();
        systemManager.RegisterSystem<PositionSystem>();
        systemManager.RegisterSystem<EntityAndPositionSystem>();
        systemManager.RegisterSystem<EntityAndBufferAndPositionSystem>();
        systemManager.RegisterSystem<PositionVelocitySystem>();
        systemManager.RegisterSystem<EntityPositionVelocitySystem>();
        systemManager.RegisterSystem<EntityAndBufferPositionVelocitySystem>();
        systemManager.RegisterSystem<TaggedSystemWithEntity>();
        systemManager.RegisterSystem<TaggedSystemWithoutEntity>();
        systemManager.RegisterSystem<MultiTaggedSystem>();
        systemManager.RegisterSystem<OnlyTagSystem>();

        auto simpleEntity = entityManager.createEntity();

        auto posEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(posEntity);

        auto posVelEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(posVelEntity);
        entityManager.addComponent<Velocity>(posVelEntity);

        auto taggedEntity = entityManager.createEntity();
        entityManager.addComponent<Position>(taggedEntity);
        entityManager.addComponent<FirstTag>(taggedEntity);
        entityManager.addComponent<SecondTag>(taggedEntity);

        auto onlyTaggedEntity = entityManager.createEntity();
        entityManager.addComponent<ThirdTag>(onlyTaggedEntity);

        systemManager.SetupGroups();

        std::cout << "========================================" << std::endl;
        std::cout << "        Running System Update Test      " << std::endl;
        std::cout << "========================================" << std::endl;

        world.Update(0.016);

//        double deltaTime = 0.016;
//
//        const auto& systemState = systemManager.createSystemState();
//
//        for (const auto &group: systemManager.GetSystemGroups()) {
//            group->Update(deltaTime, registry, systemState);
//        }

        std::cout << "========================================" << std::endl;
        std::cout << "         Test finished." << std::endl;
        std::cout << "========================================" << std::endl;

        // Ожидаемый вывод в консоли:
        // -> SimpleSystem::Update(double) called.
        // -> EntityOnlySystem::Update(double, Entity) called for entity ...
        // -> PositionSystem::Update(double, Position&) called.
        // -> EntityAndPositionSystem::Update(double, Entity, Position&) called for entity ...
        // -> PositionVelocitySystem::Update(double, Position&, Velocity&) called.
        // -> EntityPositionVelocitySystem::Update(double, Entity, Position&, Velocity&) called for entity ...
        // -> TaggedSystemWithEntity::Update(double, Entity, Position&) with FirstTag called for entity ...
        // -> TaggedSystemWithoutEntity::Update(double, Position&, Velocity&) with SecondTag called.
        // -> MultiTaggedSystem::Update(double, Entity, Position&) with FirstTag and SecondTag called.
        // -> OnlyTagSystem::Update(double, Entity) with ThirdTag called.

        return 0;
    }
}
// Объявляем CONSTRUCTOR_ARGS для всех систем
using namespace Test_SystemMethodResolver;
CONSTRUCTOR_ARGS(SimpleSystem);
CONSTRUCTOR_ARGS(EntityOnlySystem);
CONSTRUCTOR_ARGS(PositionSystem);
CONSTRUCTOR_ARGS(EntityAndPositionSystem);
CONSTRUCTOR_ARGS(PositionVelocitySystem);
CONSTRUCTOR_ARGS(EntityPositionVelocitySystem);
CONSTRUCTOR_ARGS(TaggedSystemWithEntity);
CONSTRUCTOR_ARGS(TaggedSystemWithoutEntity);
CONSTRUCTOR_ARGS(MultiTaggedSystem);
CONSTRUCTOR_ARGS(OnlyTagSystem);
