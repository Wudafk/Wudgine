#include "ECS/SystemGroup/SystemGroup.hpp"

#include "ECS/groups/SimulationSystemGroup/BeginSimulationGroup.hpp"
#include "ECS/groups.hpp"

namespace Test_SystemDependencies {
    // Объявляем одну группу для тестирования
    class TestSingleUpdateGroup final : public ECS::SystemGroup {
    public:
        // Используем макрос SYSTEM_DEPENDENCIES, чтобы указать
        // что эта группа должна быть вложена в корневую группу по умолчанию.
        // Вы также можете указать другую группу, например:
        // SYSTEM_DEPENDENCIES(UpdateInGroup<MyParentGroup>)
        SYSTEM_DEPENDENCIES(UpdateInGroup<BeginSimulationGroup>)

        explicit TestSingleUpdateGroup() : SystemGroup(typeid(TestSingleUpdateGroup), "TestSingleUpdateGroup") {}

        // У группы нет своей логики обновления, поэтому метод Update() может быть пустым
        void Update(double deltaTime) {}
    };

    // Мы будем записывать порядок выполнения в этот статический член
    using ExecutionOrder = std::shared_ptr<std::vector<std::string>>;
    ExecutionOrder executionOrder = nullptr;

    // Система, которая обновляется в одной группе
    class FirstSystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestSingleUpdateGroup>);
        FirstSystem() : iSystem() {};

        void Update(double deltaTime) {
            if (executionOrder) {
                executionOrder->push_back("FirstSystem");
            }
        }
    };

    // Система, которая находится в той же группе, но зависит от FirstSystem
    class SecondSystem : public iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<TestSingleUpdateGroup>, UpdateBefore<FirstSystem>);

        void Update(double deltaTime) {
            if (executionOrder) {
                executionOrder->push_back("SecondSystem");
            }
        }
    };

    void run() {
        _w();

        ECS::World world;

        ECS::SystemManager &systemManager = *world.getSystemManager();

        executionOrder = std::make_shared<std::vector<std::string>>();

        systemManager.RegisterSystem<TestSingleUpdateGroup>();

        // Регистрируем обе системы в одной и той же группе
        systemManager.RegisterSystem<FirstSystem>();
        systemManager.RegisterSystem<SecondSystem>();

        systemManager.SetupGroups();

        world.Update(0.016);

        std::vector<std::string> expectedOrder = {
                "SecondSystem", "FirstSystem"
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
CONSTRUCTOR_ARGS(Test_SystemDependencies::TestSingleUpdateGroup);
CONSTRUCTOR_ARGS(Test_SystemDependencies::FirstSystem);
CONSTRUCTOR_ARGS(Test_SystemDependencies::SecondSystem);