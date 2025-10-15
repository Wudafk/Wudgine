#include "ECS/World/World.hpp"
#include "ECS/components/LinkedEntityGroup.hpp"
#include "ECS/systems/LinkedEntityGroupDestroySystem.hpp"
#include <iostream>

namespace Test_LinkedEntityGroup {
    void run() {
        World world;
        EntityManager& entityManager = *world.getEntityManager();
        ECS::SystemManager &systemManager = *world.getSystemManager();

//        ECS::EntityCommandBuffer::registerComponentHandler(
//                entt::type_hash<LinkedEntityGroup>::value(),
//                [](entt::registry &reg, Entity ent, const std::any &data) {
//                    const auto &comp_data = std::any_cast<const LinkedEntityGroup &>(data);
//                    reg.emplace<LinkedEntityGroup>(ent, comp_data);
//                });

        // Регистрируем систему уничтожения
//        systemManager.RegisterSystem<ECS::LinkedEntityGroupDestroySystem>();
//        systemManager.RegisterSystem<ECS::EntityCommandBufferSystem>();

        // Настраиваем группы. Это создаст EndOfFrameGroup

        // 1. Создаем родительскую сущность (машину)
        auto car_entity = entityManager.createEntity();

        // 2. Создаем дочерние сущности (колеса)
        auto wheel1 = entityManager.createEntity();
        auto wheel2 = entityManager.createEntity();
        auto wheel3 = entityManager.createEntity();

        // 3. Создаем компонент LinkedEntityGroup для машины
        entityManager.addComponent<ECS::LinkedEntityGroup>(car_entity);
        auto &group = entityManager.getComponent<ECS::LinkedEntityGroup>(car_entity);
        group.entities.push_back(wheel1);
        group.entities.push_back(wheel2);
        group.entities.push_back(wheel3);

        std::cout << "Initial state: " << entityManager.size() << " entities" << std::endl;

        // 4. Помечаем машину для уничтожения. Это должно запустить систему.
        entityManager.addComponent<ECS::OnDestroyTag>(car_entity);

        std::cout << "entityManager.hasComponent<ECS::OnDestroyTag>(car_entity): " << entityManager.hasComponent<ECS::OnDestroyTag>(car_entity) << std::endl;

//        const auto &systemState = systemManager.createSystemState();
//        auto &registry = world.getRegistry();

        world.Update(0.016);

//        // 5. Выполняем цикл обновления, чтобы система-разрушитель сработала
//        for (const auto &group: systemManager.GetSystemGroups()) {
//            group->Update(0.016, registry, systemState);
//        }

        std::cout << "Final state: " << entityManager.size() << " entities" << std::endl;

        std::cout << systemManager.getRootGroup()->HierarchyToString() << std::endl;

        // Ожидаемый результат: все 4 сущности (машина и 3 колеса) должны быть удалены
        // и счетчик сущностей должен стать 0.
        DEBUG::Assert(entityManager.size() == 0, "All entities in the linked group were not destroyed.");
    }
}

