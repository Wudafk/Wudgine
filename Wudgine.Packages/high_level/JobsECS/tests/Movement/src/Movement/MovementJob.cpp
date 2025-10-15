#include "MovementJob.hpp"

namespace JobsECS_Tests::Movement {
    // В реальном C++ мы не можем передавать компоненты напрямую в Execute(),
    // поэтому мы будем использовать entt::registry для доступа к ним.
    void MovementJob::Execute(entt::entity p_entity) {
        // Мы используем entt::get<T> для доступа к компонентам
        auto& position = registry.get<PositionComponent>(p_entity);
        const auto& velocity = registry.get<VelocityComponent>(p_entity);

        position.x += velocity.x * p_deltaTime;
        position.y += velocity.y * p_deltaTime;
    }
}