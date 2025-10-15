#pragma once

#include "JobsECS/iJobEntity.hpp"
#include "Components/VelocityComponent.hpp"
#include "Components/PositionComponent.hpp"
#include <entt/entt.hpp>

namespace JobsECS_Tests::Movement {

    // Структура задания, которая соответствует iJobEntity
    // Она работает с компонентами PositionComponent и VelocityComponent
    class MovementJob : public JobsECS::iJobEntity<MovementJob> {
    public:
        // Публичные поля для данных, которые нужны заданию.
        // Это аналог полей в C# структурах Unity Jobs.
        double p_deltaTime;

        // Метод Execute, который будет вызван для каждой сущности
        // с компонентами PositionComponent и VelocityComponent
        void Execute(entt::entity p_entity) override;
    };
}