#pragma once
#include <functional>
#include <tuple>
#include <type_traits>

namespace ECS {
    /**
 * @brief Вспомогательный класс для извлечения сигнатуры вызова из лямбда-функций и указателей на методы.
 *
 * @tparam T Тип, из которого нужно извлечь сигнатуру.
 */
    template<typename T>
    struct LambdaTraits;

    // Специализация для указателей на методы
    template<typename ClassType, typename Return, typename... Args>
    struct LambdaTraits<Return(ClassType::*)(Args...)> {
        using ReturnType = Return;
        using ArgsTuple = std::tuple<Args...>;
    };

    // Специализация для константных указателей на методы
    template<typename ClassType, typename Return, typename... Args>
    struct LambdaTraits<Return(ClassType::*)(Args...) const> {
        using ReturnType = Return;
        using ArgsTuple = std::tuple<Args...>;
    };

    // Специализация для простых указателей на функции
    template<typename Return, typename... Args>
    struct LambdaTraits<Return(*)(Args...)> {
        using ReturnType = Return;
        using ArgsTuple = std::tuple<Args...>;
    };

    // Специализация для функциональных объектов (лямбда-функции, функторы)
    template<typename T>
    struct LambdaTraits : public LambdaTraits<decltype(&T::operator())> {};

    /*

    // Вспомогательный класс для извлечения аргументов из лямбды
    template<typename T>
    struct LambdaTraits : public LambdaTraits<decltype(&T::operator())> {};

    // Специализация для неконстантного operator()
    template<typename ClassType, typename Return, typename... Args>
    struct LambdaTraits<Return(ClassType::*)(Args...)> {
        using ArgsTuple = std::tuple<Args...>;
    };

    // Специализация для константного operator()
    template<typename ClassType, typename Return, typename... Args>
    struct LambdaTraits<Return(ClassType::*)(Args...) const> {
        using ArgsTuple = std::tuple<Args...>;
    };
     */
}