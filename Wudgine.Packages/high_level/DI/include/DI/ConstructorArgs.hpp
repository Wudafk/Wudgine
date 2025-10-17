#pragma once

#include <tuple> // Необходим для std::tuple
#include <memory>

// namespace Wu::DI {
    // Базовый шаблон ConstructorArgs.
    // По умолчанию он не имеет определения 'type'.
    // Это сделано намеренно: если вы попытаетесь использовать ConstructorArgs для класса,
    // для которого не была сделана специализация (с помощью макроса CONSTRUCTOR_ARGS),
    // вы получите ошибку компиляции. Это хорошо, так как заставляет вас
    // явно определить зависимости для каждого инжектируемого класса.
    // Вспомогательный класс для извлечения типов аргументов
    // --- Вспомогательный шаблон для извлечения типов аргументов конструктора ---
    // Этот шаблон использует SFINAE для определения, имеет ли класс конструктор с аргументами.
    template<typename T>
    struct ConstructorArgs {
    private:
        template<typename C, typename... Args>
        static auto test(int) -> decltype(std::make_shared<C>(std::declval<Args>()...), std::tuple<Args...>{});

        template<typename C>
        static auto test(...) -> std::tuple<>;

    public:
        using type = decltype(test<T>(0));
    };

    // // Специализация для void
    // template <>
    // struct ConstructorArgs<void> {
    //     using type = std::tuple<>;
    // };


// } // namespace DI

#define CONSTRUCTOR_ARGS_NEW(CLASS, ...) \
using ConstructorType = std::tuple<__VA_ARGS__>; \

// #define CONSTRUCTOR_ARGS(CLASS, ...) \
// template <> \
// struct ConstructorArgs<CLASS> { \
// using type = std::tuple<__VA_ARGS__>; \
// } \
//
// #define CONSTRUCTOR_ARGS2(CLASS, ...) \
// namespace DI { \
// template <> \
// struct ConstructorArgs<CLASS> { \
// using type = std::tuple<__VA_ARGS__>; \
// }; \
// } \
// Макрос для определения сигнатуры конструктора класса.
// CLASS - имя класса, для которого определяется сигнатура.
// ARGS  - список типов аргументов конструктора, обернутый в std::tuple<...>.
//
// Пример использования:
// CONSTRUCTOR_ARGS(MyService, std::tuple<ILogger&, IDatabaseService*>)


/* Закрываем пространство имен DI */
