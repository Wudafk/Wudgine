#pragma once
#include <tuple>
#include <type_traits>

#include "SystemDependencyTraits.hpp"
#include "SystemMarkers.hpp"
#include "DI/ConstructorArgs.hpp"

namespace ECS {
    // using namespace Wu::DI;

    // Вспомогательный класс для поиска маркеров, принимающих типовые аргументы
    template<template<typename...> class TMarker, typename... TArgs>
    struct FindMarker;

    // Рекурсивная специализация для поиска
    template<template<typename...> class TMarker, typename T, typename... Rest>
    struct FindMarker<TMarker, T, Rest...> {
        using type = typename FindMarker<TMarker, Rest...>::type;
    };

    // Специализация для совпадения: возвращаем найденный тип
    template<template<typename...> class TMarker, typename... MarkerArgs, typename... Rest>
    struct FindMarker<TMarker, TMarker<MarkerArgs...>, Rest...> {
        using type = TMarker<MarkerArgs...>;
    };

    // Базовый случай, если ничего не найдено
    template<template<typename...> class TMarker>
    struct FindMarker<TMarker> {
        using type = void;
    };

    // Вспомогательный класс для поиска маркеров, принимающих нетиповые аргументы (например, int)
    template<template<int> class TMarker, typename... TArgs>
    struct FindNonTypeMarker;

    // Рекурсивная специализация для поиска
    template<template<int> class TMarker, typename T, typename... Rest>
    struct FindNonTypeMarker<TMarker, T, Rest...> {
        using type = typename FindNonTypeMarker<TMarker, Rest...>::type;
    };

    // Специализация для совпадения: возвращаем найденный тип
    template<template<int> class TMarker, int Value, typename... Rest>
    struct FindNonTypeMarker<TMarker, TMarker<Value>, Rest...> {
        using type = TMarker<Value>;
    };

    // Базовый случай, если ничего не найдено
    template<template<int> class TMarker>
    struct FindNonTypeMarker<TMarker> {
        using type = Fps<0>;
    };

    // 1. Объявляем основной шаблон хелпера
    template <typename TTuple>
    struct PopFrontT;

    template <typename TTuple>
    struct PopFrontT {
        // Безопасное определение: если это не std::tuple, возвращаем пустой кортеж.
        using type = std::tuple<>;
    };

    // 2. Создаем частичную специализацию для std::tuple
    // Она "ловит" первый тип в TFirst, а все остальные - в пачку TRest...
    template <typename TFirst, typename... TRest>
    struct PopFrontT<std::tuple<TFirst, TRest...>> {
        // 3. Наш результат - это новый tuple, состоящий только из TRest...
        using type = std::tuple<TRest...>;
    };

    // Вспомогательный псевдоним для удобства
    template <typename TTuple>
    using pop_front_t = typename PopFrontT<TTuple>::type;

    // Главный парсер конфигурации системы
    template<typename... TArgs>
    struct SystemConfigParser {
    public:
        using OrderType = typename FindMarker<Sorting, TArgs...>::type;
        using FilterType = typename FindMarker<Filter, TArgs...>::type;
        using ReactiveType = typename FindMarker<Changed, TArgs...>::type;
        using ConstructorType = typename FindMarker<Constructor, TArgs...>::type;

        static constexpr int Frequency = FindNonTypeMarker<Fps, TArgs...>::type::value;

        using Dependencies = OrderType;
        // SYSTEM_DEPENDENCIES(OrderType...);
        // // Хелпер для безопасного извлечения первого типа или void, если кортеж пуст
        // template<typename TTuple>
        // struct GetFirstArgOrVoid {
        //     using type = void; // По умолчанию void
        // };
        //
        // template<typename TFirst, typename... TRest>
        // struct GetFirstArgOrVoid<std::tuple<TFirst, TRest...>> {
        //     using type = TFirst; // Специализация для непустого кортежа
        // };

        // 1. Проверка: найден ли ConstructorType (т.е. это НЕ void)?
        // static constexpr bool HasConstructorArgs = !std::is_same_v<ConstructorType, void>;
        //
        // // 2. Безопасное определение FirstConstructorArg
        // // Если HasConstructorArgs == true, то берем первый элемент из ConstructorType.
        // // Иначе - void.
        // using FirstConstructorArg = std::conditional_t<
        //     HasConstructorArgs,
        //     typename GetFirstArgOrVoid<ConstructorType>::type,
        //     void
        // >;
        //
        // // 3. Безопасное определение ConstructorTuple
        // // Если HasConstructorArgs == true, то применяем pop_front_t к ConstructorType.
        // // Иначе - пустой кортеж.
        // using ConstructorTuple = std::conditional_t<
        //     HasConstructorArgs,
        //     pop_front_t<ConstructorType>,
        //     std::tuple<> // Замена на пустой кортеж, если маркер не найден
        // >;
        //
        // // CONSTRUCTOR_ARGS_NEW(ConstructorType);
        //
        // // Теперь вы можете безопасно получить размер, если он нужен:
        // static constexpr size_t ConstructorArgsCount =
        //     HasConstructorArgs ? std::tuple_size_v<ConstructorType> : 0;
        //
        // // // Проверка (например, в if constexpr):
        // // if constexpr (ConstructorArgsSize > 0) {
        // //     // ...
        // // }
        // //
        // // // Используем наш безопасный хелпер
        // // using FirstConstructorArg = typename GetFirstArgOrVoid<ConstructorType>::type;
        // //
        // // // Теперь FirstConstructorArg будет либо первым типом, либо void, и ошибки компиляции не будет
        // // // using ConstructorArgs = ::ConstructorArgs<FirstConstructorArg>;
        // //
        // // // struct ConstructorArgs<FirstConstructorArg> {
        // //     using ConstructorTuple = pop_front_t<ConstructorType>;
        // // // };
    };
}