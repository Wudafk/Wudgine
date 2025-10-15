#include "entt/entt.hpp"
#include "DI/DIContainer.hpp"

namespace Physics {
    class test {
        public:
            entt::entity entity;
            Wu::DI::DIContainer diContainer;
    };
    // class PhysicsSystem {
    //     SYSTEM_DEPENDENCIES(
    //         UpdateInGroup<SimulationSystemGroup, true>,
    //         UpdateAfter<MovementSystem>
    //     );
    //
    //     void on_create() { /* ... */ }
    //     void process(entt::entity entity, double deltaTime, Position& pos) {
    //         // Логика физики
    //     }
}
