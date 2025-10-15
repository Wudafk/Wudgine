#pragma once
#include <iostream>

#include "ECS/System/iSystemNew.hpp"
#include "ECS/System/SystemMarkers.hpp"
#include "Gameplay/components/Position.hpp"
#include "Gameplay/components/Rotation.hpp"
#include "ECS/components/Parent.hpp"

namespace ECS {
//
// #include "EntityView.hpp"
// #include "EntityQueryFilter.hpp"
// #include "MyComponents.hpp" // Ваши компоненты

    // 1. Определяем фильтр как тип
    using MyQueryFilter = ECS::QueryFilter<
        ECS::With<Position, Velocity>,
        ECS::Exclude<IsDisabled>,
        ECS::Any<Player, Enemy>
    >;

    // 2. Создаем экземпляр EntityView с этим типом
    ECS::EntityView<MyQueryFilter> myView(registry, MyQueryFilter{});

    // 3. Вызываем метод Each с лямбдой
    myView.Each([&](const Entity& entity, Position& pos, Velocity& vel) {
        // Ваша логика
        pos.x += vel.x;
    });

    // Класс системы
    class UnitBarsSystem : public iSystemNew<
        Ordering<Order<
            UpdateInGroup<Gameplay::Position>,
            CreateAfter<Gameplay::Rotation>,
            CreateBefore<Gameplay::Rotation>,
            UpdateAfter<Gameplay::Rotation>,
            UpdateBefore<Gameplay::Rotation>
        >>,
        Fps<30>,
        Filter<QueryFilter<
            With<Gameplay::Position>,
            Without<Gameplay::Rotation>,
            Any<Gameplay::Parent, Gameplay::Rotation>
        >>,
        Reactive<ReactiveFilter<
            Changed<Gameplay::Position, Gameplay::Rotation>
        >>
    > {
    private:
        // Используем псевдонимы для ясности внутри класса
        using MyQueryFilter = typename UnitBarsSystem::FilterType;
        using MyReactiveFilter = typename UnitBarsSystem::ReactiveFilterType;
        using MyOrder = typename UnitBarsSystem::OrderType;
        static constexpr int MyFrequency = UnitBarsSystem::Frequency;

    public:
        void Update() {
            // ... Здесь вы используете MyQueryFilter, MyReactiveFilter, etc.
            std::cout << "UnitBarsSystem updating at " << MyFrequency << " FPS.\n";
            std::cout << "Filter With: " << std::tuple_size_v<typename MyQueryFilter::With> << " components.\n";
        }
    };
}