// #pragma once
//
// #include <tuple>
//
// namespace DI {
//     // Базовый шаблон
//     template <typename T>
//     struct FunctionTraits;
//
//     // Специализация для обычных функций
//     template <typename R, typename... Args>
//     struct FunctionTraits<R(Args...)> {
//         using args_tuple = std::tuple<Args...>;
//     };
//
//     // Специализация для лямбда-выражений и функциональных объектов
//     template <typename T>
//     struct FunctionTraits : public FunctionTraits<decltype(&T::operator())> {};
//
//     // Специализация для указателей на методы
//     template <typename C, typename R, typename... Args>
//     struct FunctionTraits<R(C::*)(Args...)> {
//         using args_tuple = std::tuple<Args...>;
//     };
// }