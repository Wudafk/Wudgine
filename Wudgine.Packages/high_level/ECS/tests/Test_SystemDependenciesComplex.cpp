#include "ECS/System/SystemManager.hpp"
#include "DI/DIContainer.hpp"
#include "DI/ConstructorArgs.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <stdexcept>
#include <algorithm>

#include "ECS/systems/DynamicBufferSystem.hpp"

namespace Test_SystemDependenciesComplex {
//#pragma once
//
//#include <entt/entt.hpp>
//#include <vector>
//#include <functional>
//#include <memory>
//#include <typeindex>
//
//#include "ECS/api/iBaseSystem.hpp"
////#include "ECS/DynamicBuffer.hpp"
////#include "Debug/Debug.hpp"
#include "ECS/System/SystemDependencyTraits.hpp"
    ////#include "DI/ConstructorArgs.hpp"
//#include "ECS/SystemState.hpp"

        // Вспомогательная структура для хранения команды
//    struct DynamicBufferCommand {
//        Entity entity;
//        std::type_index componentType;
//        std::function<void()> command;
//    };

    // Маркеры для групп

    class PhysicsGroup final : public ECS::SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>)

        explicit PhysicsGroup() : SystemGroup(typeid(PhysicsGroup), "PhysicsGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

    class RenderGroup final : public ECS::SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>, UpdateAfter<PhysicsGroup>)

        explicit RenderGroup() : SystemGroup(typeid(RenderGroup), "RenderGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

    class UIGroup final : public ECS::SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>, UpdateAfter<RenderGroup>)

        explicit UIGroup() : SystemGroup(typeid(UIGroup), "UIGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

    // Мы будем записывать порядок выполнения в этот статический член
    using ExecutionOrder = std::shared_ptr<std::vector<std::string>>;
    ExecutionOrder executionOrder = nullptr;

    // Система, которая находится в группе PhysicsGroup
    class PhysicsSystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<PhysicsGroup>);
        PhysicsSystem() = default;

        void Update(double deltaTime) {
            // Обращение к статическому полю
            if (executionOrder) {
                executionOrder->push_back("PhysicsSystem");
            }
        }
    };

    // Система, которая находится в группе RenderGroup
    class RenderSystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<RenderGroup>);
        RenderSystem() = default;

        void Update(double deltaTime) {
            if (executionOrder) {
                executionOrder->push_back("RenderSystem");
            }
        }
    };

    // Система, которая находится в группе UIGroup
    class UISystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<UIGroup>);
        UISystem() = default;

        void Update(double deltaTime) {
            if (executionOrder) {
                executionOrder->push_back("UISystem");
            }
        }
    };

    // Система, которая находится в группе по умолчанию
    class FinalSystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateAfter<UIGroup>);
        FinalSystem() = default;

        void Update(double deltaTime) {
            if (executionOrder) {
                executionOrder->push_back("FinalSystem");
            }
        }
    };

    void run() {
        ECS::World world;
        ECS::SystemManager& systemManager = *world.getSystemManager();

        systemManager.RegisterSystem<PhysicsGroup>();
        systemManager.RegisterSystem<RenderGroup>();
        systemManager.RegisterSystem<UIGroup>();


        // Инициализируем статический вектор перед каждым тестом
        executionOrder = std::make_shared<std::vector<std::string>>();

        // Регистрируем все системы
        systemManager.RegisterSystem<PhysicsSystem>();
        systemManager.RegisterSystem<RenderSystem>();
        systemManager.RegisterSystem<UISystem>();
        systemManager.RegisterSystem<FinalSystem>();


        systemManager.SetupGroups();

        world.Update(0.016);


        std::vector<std::string> expectedOrder = {
                "PhysicsSystem", "RenderSystem", "UISystem", "FinalSystem"
        };

        std::cout << systemManager.getRootGroup()->HierarchyToString() << std::endl;

        if (expectedOrder == *executionOrder) {
            std::cout << "SUCCESS: The systems were updated in the correct order." << std::endl;
        } else {
            std::cerr << "FAILURE: The system update order is incorrect." << std::endl;
            std::cerr << "Expected: " << std::endl;
            for (const auto& name : expectedOrder) {
                std::cerr << " - " << name << std::endl;
            }
            std::cerr << "Actual: " << std::endl;
            for (const auto& name : *executionOrder) {
                std::cerr << " - " << name << std::endl;
            }
            throw std::runtime_error("System update order mismatch.");
        }


    }
}

CONSTRUCTOR_ARGS(Test_SystemDependenciesComplex::PhysicsSystem);
CONSTRUCTOR_ARGS(Test_SystemDependenciesComplex::RenderSystem);
CONSTRUCTOR_ARGS(Test_SystemDependenciesComplex::UISystem);
CONSTRUCTOR_ARGS(Test_SystemDependenciesComplex::FinalSystem);
