#pragma once
#include <tuple>
#include <type_traits>

namespace ECS {

    // Маркеры для фильтров (для обеих структур)
    template<typename... T> struct With { using Components = std::tuple<T...>; };
    template<typename... T> struct Exclude { using Components = std::tuple<T...>; };
    template<typename... T> struct Any { using Components = std::tuple<T...>; };
    template<typename... T> struct Changed { using Components = std::tuple<T...>; };
    template<typename... T> struct Shared { using Components = std::tuple<T...>; };
    template<typename... T> struct Tag { using Components = std::tuple<T...>; };


    // --- Для Иерархической (вложенной) структуры ---
    // Главные контейнеры
    // template<typename... Args> struct Filter { using Types = std::tuple<Args...>; };
    // template<typename... Args> struct Order { using Types = std::tuple<Args...>; };

    // Конкретные типы

    // --- Для Плоской структуры ---
    template<typename... Args> struct Filter { using args = std::tuple<Args...>; };
    template<typename... Args> struct Sorting { using args = std::tuple<Args...>; };
    template<typename... Args> struct Constructor { using args = std::tuple<Args...>; };

    template<typename... Args> struct Priority { using args = std::tuple<Args...>; };

    // Маркеры для системных настроек
    template<int T_Fps> struct Fps { static constexpr int value = T_Fps; };
}