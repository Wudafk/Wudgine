#include "ECS/System/iSystem.hpp"
#include "ECS/System/SystemManager.hpp"
#include "ECS/World/World.hpp"
#include "ECS/DynamicBuffer/DynamicBuffer.hpp"
#include "ECS/groups.hpp"
#include "DI/DIContainer.hpp"
#include "DI/ConstructorArgs.hpp"
#include "DI/DependencyResolver.hpp"

//#include "Jolt/Math/Vec3.h"

//using namespace ECS;
//using namespace ECS;
//using namespace DI;

namespace Test_DynamicBuffer {

    struct Vec3 {
        float x;
        float y;
        float z;

        Vec3() {
            x = 0;
            y = 0;
            z = 0;
        }

        Vec3(float p_x, float p_y, float p_z) {
            x = p_x;
            y = p_y;
            z = p_z;
        }
    };

    struct MyBufferElementData : iBufferElementData {
        Vec3 value;
        MyBufferElementData() : iBufferElementData() {value={0,0,0};}
        MyBufferElementData(float p_x, float p_y, float p_z) : iBufferElementData() {
            value={p_x,p_y,p_z};
        }

    };

    // Тестовая система, которая создает сущность и добавляет элементы в буфер
    class TestAddElementsSystem final : public ECS::iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<ECS::BeginSimulationGroup>)

        explicit TestAddElementsSystem() : iSystem() {}

        void Update(double deltaTime, const SystemState& systemState) {
            if (!ran) {
                entity = systemState.entityManager.createEntity();

                systemState.entityManager.addComponent<ECS::DynamicBuffer<MyBufferElementData>>(entity);

                // 2. Add elements by calling the method on the system
                systemState.dynamicBufferSystem.add<MyBufferElementData>(entity, {1.0f, 2.0f, 3.0f});
                systemState.dynamicBufferSystem.add<MyBufferElementData>(entity, {4.0f, 5.0f, 6.0f});
                systemState.dynamicBufferSystem.add<MyBufferElementData>(entity, {7.0f, 8.0f, 9.0f});

                std::cout << "TestAddElementsSystem: Added 3 elements to buffer commands." << std::endl;
                ran = true;
            }
        }

    private:
        Entity entity{entt::null};
        bool ran = false;
    };

    // Тестовая система, которая проверяет результат
    class TestVerifyBufferSystem : public ECS::iSystem<Filter<>> {
    public:
        SYSTEM_DEPENDENCIES(UpdateInGroup<ECS::SimulationSystemGroup>, UpdateAfter<ECS::EndSimulationGroup>)

        explicit TestVerifyBufferSystem() : iSystem() {}

        void Update(double deltaTime, const SystemState& p_systemState) {
            auto view = p_systemState.entityManager.getRegistry()->view<DynamicBuffer<MyBufferElementData>>();
            if (!view.empty()) {
                for (auto entity : view) {
                    const auto& buffer = view.get<DynamicBuffer<MyBufferElementData>>(entity);
                    DEBUG::Assert(buffer.data_.size() == 3, "Size: ", buffer.data_.size());

                    DEBUG::Assert(buffer[0].value.x == 1.0f);
                    DEBUG::Assert(buffer[0].value.y ==2.0f);
                    DEBUG::Assert(buffer[0].value.z ==3.0f);

                    DEBUG::Assert(buffer[1].value.x ==4.0f);
                    DEBUG::Assert(buffer[1].value.y ==5.0f);
                    DEBUG::Assert(buffer[1].value.z ==6.0f);

                    DEBUG::Assert(buffer[2].value.x ==7.0f);
                    DEBUG::Assert(buffer[2].value.y ==8.0f);
                    DEBUG::Assert(buffer[2].value.z ==9.0f);

                    std::cout << "TestVerifyBufferSystem: All buffer elements verified successfully." << std::endl;
                }
            }
        }
    };

    void run() {
        ECS::World world;

        ECS::SystemManager &systemManager = *world.getSystemManager();

        systemManager.RegisterSystem<TestAddElementsSystem>();
        systemManager.RegisterSystem<TestVerifyBufferSystem>();

        systemManager.SetupGroups();

        std::cout << systemManager.getRootGroup()->HierarchyToString() << std::endl;

        world.Update(0.016);

    }
}

CONSTRUCTOR_ARGS(Test_DynamicBuffer::TestAddElementsSystem);
CONSTRUCTOR_ARGS(Test_DynamicBuffer::TestVerifyBufferSystem);