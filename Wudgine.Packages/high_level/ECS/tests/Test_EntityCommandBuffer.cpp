#include "Debug/Debug.hpp"
#include "ECS/World/World.hpp"
#include "ECS/Entity/EntityCommandBuffer.hpp"

namespace Test_EntityCommandBuffer {
    struct Position {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    // Register the component handler for the test component
    void registerTestComponentHandlers() {
        ECS::EntityCommandBuffer::registerComponentHandler(
                entt::type_hash<Position>::value(),
                [](entt::registry &reg, Entity ent, const std::any &data) {
                    const auto &comp_data = std::any_cast<const Position &>(data);
                    reg.emplace<Position>(ent, comp_data);
                });
    }

    // Testing EntityCommandBuffer
    void run() {
        World world;
        EntityManager& entityManager = *world.getEntityManager();

        // Make sure the handler is registered
        registerTestComponentHandlers();

        // Directly create an entity outside the ECB to test destruction
        auto entity_to_destroy = entityManager.createEntity();
        auto initial_count = entityManager.size(); // This should be 1

        ECS::EntityCommandBuffer ecb;

        // 1. Record commands in the ECB
        auto entityFromEcb = ecb.createEntity();
        ecb.destroyEntity(entity_to_destroy); // Command to destroy the entity created above
        ecb.addComponent<Position>(entityFromEcb, 10.0f, 10.0f, 10.0f);
        // Command to add a component to a NEW entity

        // 2. Verify nothing has changed in the registry yet
        DEBUG::Assert(entityManager.size() == initial_count, "The entity count must not change before playback.");

        // 3. Playback commands from the ECB
        ecb.playback(entityManager);

        // 4. Verify that the changes have occurred
        // createEntity() -> +1 entity
        // destroyEntity() -> -1 entity
        // addComponent() -> does not change entity count
        // Net change: 0
        DEBUG::Assert(entityManager.size() == initial_count, "The entity count must be the same after playback.");
    }
}
