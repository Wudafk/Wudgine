#pragma once
#include <type_traits>

// namespace DIUtils {
//     // ... (has_constructor_args_type_v, has_t_constructor_type_v)
//
//     // Трейт для проверки существования всего пути: T::ConstructorType::args
//     template<typename T, typename = void>
//     struct has_t_constructor_args_path : std::false_type {};
//
//     // Специализация, ограниченная для типов T, у которых:
//     // 1. T::ConstructorType существует И является классом/структурой.
//     // 2. И в этом классе/структуре существует член ::args.
//     template<typename T>
//     struct has_t_constructor_args_path<T,
//         std::enable_if_t<
//             std::is_class_v<typename T::ConstructorType> && // <--- НОВАЯ ЗАЩИТА: ПРОВЕРКА КЛАССА
//             !std::is_same_v<typename T::ConstructorType, void> // <--- ЗАЩИТА: НЕ void
//         ,
//         std::void_t<
//             typename T::ConstructorType::args // <- Проверяется только если условия выше истинны
//         >>
//     > : std::true_type {};
//
//     template<typename T>
//     constexpr bool has_t_constructor_args_path_v = has_t_constructor_args_path<T>::value;
// }
namespace DIUtils {
    // 1. Проверяет, существует ли T::ConstructorType и не является ли он void
    template<typename T, typename = void>
    struct has_valid_t_constructor_type : std::false_type {};

    template<typename T>
    struct has_valid_t_constructor_type<T,
        std::void_t<
            typename T::ConstructorType,
            std::enable_if_t<!std::is_same_v<typename T::ConstructorType, void>>
        >
    > : std::true_type {};

    template<typename T>
    constexpr bool has_valid_t_constructor_type_v = has_valid_t_constructor_type<T>::value;


    // 2. Трейт для проверки всего пути: T::ConstructorType::args
    // Он сработает ТОЛЬКО, если T::ConstructorType существует, не void, И имеет ::args
    template<typename T, typename = void>
    struct has_t_constructor_args_path : std::false_type {};

    template<typename T>
    struct has_t_constructor_args_path<T,
        // Если has_valid_t_constructor_type_v<T> истинно (т.е., T::ConstructorType существует и не void)
        std::enable_if_t<has_valid_t_constructor_type_v<T>,
            // Тогда безопасно проверяем ::args внутри этой специализации
            std::void_t<typename T::ConstructorType::args>
        >
    > : std::true_type {};

    template<typename T>
    constexpr bool has_t_constructor_args_path_v = has_t_constructor_args_path<T>::value;
}

namespace DIUtils {
    // --- Шаг 1: Безопасный Трейт-Извлекатель ---

    // Базовый шаблон: возвращает тип-заглушку (void), если T::ConstructorType::args невалиден
    template<typename T, typename = void>
    struct get_t_constructor_args_safe_helper {
        using type = void;
    };

    // Специализация: Срабатывает, если весь путь синтаксически корректен.
    // std::void_t<...> используется здесь для SFINAE-проверки.
    template<typename T>
    struct get_t_constructor_args_safe_helper<T,
        std::void_t<typename T::ConstructorType::args>
    > {
        // Мы возвращаем сам кортеж аргументов.
        using type = typename T::ConstructorType::args;
    };

    template<typename T>
    using get_t_constructor_args_safe_t = typename get_t_constructor_args_safe_helper<T>::type;

    // ... (Остальные трейты: has_constructor_args_v, get_safe_args_type_t и т.д.)
}

namespace Wu::DI::detail {
    // Вспомогательный трейт для проверки конструктора по индексам
    template<typename T, typename TTuple, std::size_t... I>
    constexpr bool is_tuple_constructible_impl(std::index_sequence<I...>) {
        // Здесь мы разворачиваем пакет типов, используя std::tuple_element_t
        // Мы используем std::decay_t, чтобы получить "чистый" тип для конструктора.
        // Используем std::is_constructible_v для проверки, может ли T быть построен
        // из типов элементов кортежа TTuple.
        return std::is_constructible_v<T,
                    decltype(std::get<I>(std::declval<TTuple>()))...>;
    }

    // Главный трейт для проверки конструируемости из кортежа
    template<typename T, typename TTuple>
    constexpr bool is_tuple_constructible_v = detail::is_tuple_constructible_impl<T, TTuple>(
        // Создаем последовательность индексов от 0 до N-1, где N - размер кортежа
        std::make_index_sequence<std::tuple_size_v<TTuple>>{}
    );

}

namespace DIUtils {
    // --- Трейты для проверки наличия типов ---

    // 1. Проверяет наличие ConstructorArgs<T>::type (Ваш существующий трейт)
    // template<typename T, typename = void>
    // struct has_constructor_args_type : std::false_type {};
    // template<typename T>
    // struct has_constructor_args_type<T, std::void_t<typename ConstructorArgs<T>::type>>
    //     : std::true_type {};
    // template<typename T>
    // constexpr bool has_constructor_args_v = has_constructor_args_type<T>::value;

    // 2. Проверяет наличие T::ConstructorType
    template<typename T, typename = void>
    struct has_t_constructor_type : std::false_type {};
    template<typename T>
    struct has_t_constructor_type<T, std::void_t<typename T::ConstructorType>>
        : std::true_type {};
    template<typename T>
    constexpr bool has_t_constructor_type_v = has_t_constructor_type<T>::value;


    template<typename T, typename = void>
        struct has_args_member : std::false_type {};
    template<typename T>
    struct has_args_member<T,
        std::void_t<
            typename T::args,
            std::enable_if_t<!std::is_void_v<T>>
        >
    > : std::true_type {};
    template<typename T>
    constexpr bool has_args_member_v = has_args_member<T>::value;


    // --- Метафункция для безопасного извлечения ::args ---

    template<typename TConfig, typename = void>
        struct GetSafeArgsTypeHelper {
        // Общий случай (когда ::args отсутствует, или TConfig - это void)
        using type = TConfig;
    };

    // Специализация, которая срабатывает, ТОЛЬКО если ::args существует
    template<typename TConfig>
    struct GetSafeArgsTypeHelper<TConfig, std::enable_if_t<has_args_member_v<TConfig>>> {
        using type = typename TConfig::args;
    };

    // // Безопасно извлекает T::args (или TConfig, если T::args нет)
    // template<typename TConfig>
    // using get_safe_args_type_t = std::conditional_t<
    //     // Если TConfig - void, возвращаем std::tuple<>
    //     std::is_same_v<TConfig, void>,
    //     std::tuple<>,
    //
    //     // Иначе, используем хелпер.
    //     typename GetSafeArgsTypeHelper<TConfig>::type
    // >;
}

// --- DIUtils.hpp (Концептуально) ---
namespace DIUtils {
    // 1. Трейт: Проверка наличия типа в кортеже
    template<typename T, typename TTuple>
    struct is_type_in_tuple;

    template<typename T, typename... TList>
    struct is_type_in_tuple<T, std::tuple<TList...>>
        // Используем std::is_same_v, чтобы проверить точное совпадение типов (с учетом ссылочности)
        : std::disjunction<std::is_same<T, TList>...> {};

    template<typename T, typename TTuple>
    constexpr bool is_type_in_tuple_v = is_type_in_tuple<T, TTuple>::value;

    // 2. Метафункция: Фильтрация кортежа (удаляет типы из TSource, которые есть в TExclude)

    template<typename TTuple, typename T>
    struct push_back_tuple; // Вспомогательный трейт для добавления типа в конец кортежа

    template<typename... TList, typename T>
    struct push_back_tuple<std::tuple<TList...>, T> {
        using type = std::tuple<TList..., T>;
    };

    template<typename TSource, typename TExclude>
    struct filter_tuple_impl;

    template<typename TExclude>
    struct filter_tuple_impl<std::tuple<>, TExclude> {
        using type = std::tuple<>; // Базовый случай: пустой исходный кортеж
    };

    template<typename TFirst, typename... TRest, typename TExclude>
    struct filter_tuple_impl<std::tuple<TFirst, TRest...>, TExclude> {
        using next_filter = typename filter_tuple_impl<std::tuple<TRest...>, TExclude>::type;

        using type = std::conditional_t<
            !is_type_in_tuple_v<TFirst, TExclude>, // Если тип не найден в исключающем списке
            typename push_back_tuple<next_filter, TFirst>::type, // Добавляем его
            next_filter // Иначе пропускаем
        >;
    };

    template<typename TSource, typename TExclude>
    using filter_tuple_t = typename filter_tuple_impl<TSource, TExclude>::type;

} // namespace DIUtils

// В DIUtils.hpp

// namespace DIUtils {
//     // 1. Метафункция для преобразования типа зависимости к типу, возвращаемому DI.
//     template<typename T>
//         struct is_shared_ptr : std::false_type {};
//
//     template<typename T>
//     struct is_shared_ptr<std::shared_ptr<T>> : std::true_type {};
//
//     template<typename T>
//     constexpr bool is_shared_ptr_v = is_shared_ptr<T>::value;
//
//     // 2. Трейт: Проверяет, является ли T экземпляром std::unique_ptr<U> (для полноты)
//     template<typename T>
//     struct is_unique_ptr : std::false_type {};
//
//     template<typename T>
//     struct is_unique_ptr<std::unique_ptr<T>> : std::true_type {};
//
//     template<typename T>
//     constexpr bool is_unique_ptr_v = is_unique_ptr<T>::value;
//
//
//     // 3. Усиленная нормализация зависимости (ВАЖНОЕ ИЗМЕНЕНИЕ)
//     template<typename T>
//     using normalize_dependency_t = std::conditional_t<
//         // ПРИОРИТЕТ 1: УЖЕ умный указатель (shared/unique), сырой указатель или ссылка?
//         // Если T УЖЕ является сложным типом-оберткой, мы не трогаем его.
//         is_shared_ptr_v<T> || is_unique_ptr_v<T> || std::is_pointer_v<T> || std::is_reference_v<T>,
//         T,
//         // ПРИОРИТЕТ 2: Если это базовый тип (T, который DI должен инжектировать как shared_ptr)
//         std::shared_ptr<T>
//     >;
//
//     // 2. Новый вспомогательный трейт для нормализации всего кортежа
//     template<typename TTuple, typename = void>
//     struct normalize_tuple_dependencies;
//
//     template<typename... Args>
//     struct normalize_tuple_dependencies<std::tuple<Args...>> {
//         // Применяем normalize_dependency_t к каждому типу в кортеже
//         using type = std::tuple<normalize_dependency_t<Args>...>;
//     };
//
//     template<typename TTuple>
//     using normalize_tuple_dependencies_t = typename normalize_tuple_dependencies<TTuple>::type;
//
//     // Базовый шаблон: возвращает сам T, если ::args не найден (или T не класс)
//     template<typename T, typename = void>
//     struct get_args_member_safe_helper {
//         using type = T;
//     };
//
//     // Специализация: Срабатывает, если T является классом/структурой И имеет ::args
//     template<typename T>
//     struct get_args_member_safe_helper<T,
//         // 1. Убеждаемся, что T - это класс (исключает void, std::tuple и т.д. в некоторых реализациях)
//         std::enable_if_t<std::is_class_v<T>,
//             // 2. Проверяем наличие ::args с помощью std::void_t
//             std::void_t<typename T::args>
//         >
//     > {
//         using type = typename T::args;
//     };
//
//     template<typename T>
//     using get_args_member_safe_t = typename get_args_member_safe_helper<T>::type;
//
//
//     // Концептуально:
//     template<typename TConfig>
//     using get_safe_args_type_t = std::conditional_t<
//         // Если TConfig - это void (нет аргументов)
//         std::is_same_v<TConfig, void>,
//         std::tuple<>,
//
//         // Иначе: Сначала безопасно извлекаем ::args, если оно есть (TResult).
//         // Если ::args нет (например, TConfig - это std::tuple<>), то TResult = TConfig.
//         // Затем нормализуем зависимости в TResult.
//         normalize_tuple_dependencies_t<
//             get_args_member_safe_t<TConfig>
//         >
//     >;
// }



namespace DIUtils {
    // Трейт для проверки наличия ConstructorArgs<T>::type
    template<typename T, typename = void>
    struct has_constructor_args : std::false_type {};

    template<typename T>
    struct has_constructor_args<T, std::void_t<typename ConstructorArgs<T>::type>> : std::true_type {};

    template<typename T>
    constexpr bool has_constructor_args_v = has_constructor_args<T>::value;
}


// namespace DIUtils {
//     // Трейт для "нормализации" типа для сравнения (удаляет ссылки и std::ref)
//     template<typename T>
//     using decay_for_match_t = std::remove_cv_t<
//         std::remove_reference_t<
//             std::conditional_t<
//                 is_shared_ptr_v<T>,
//                 typename T::element_type&, // Если T = shared_ptr<X>, сравниваем с X&
//                 std::conditional_t<
//                     std::is_base_of_v<std::reference_wrapper<std::remove_reference_t<T>>, T>,
//                     typename std::reference_wrapper<std::remove_reference_t<T>>::type&, // Если T = ref_wrapper<X>, сравниваем с X&
//                     T
//                 >
//             >
//         >
//     >;
//
//     // Новая функция сравнения типов
//     template<typename T1, typename T2>
//     constexpr bool are_match_types_v = std::is_same_v<decay_for_match_t<T1>, decay_for_match_t<T2>>;
// }

//===

namespace DIUtils {
    // Безопасный трейт для извлечения ::args из TConfig
    template<typename TConfig, typename = void>
    struct get_args_member_safe {
        // Если TConfig не имеет ::args, возвращаем сам TConfig
        using type = TConfig;
    };

    template<typename TConfig>
    struct get_args_member_safe<TConfig, std::void_t<typename TConfig::args>> {
        // Если TConfig имеет ::args, возвращаем TConfig::args
        using type = typename TConfig::args;
    };

    template<typename TConfig>
    using get_args_member_safe_t = typename get_args_member_safe<TConfig>::type;

    template<typename T, typename = void>
    struct get_safe_constructor_type {
        // Если T::ConstructorType не существует (SFINAE сбой), используем void
        using type = void;
    };

    // 2. Специализация, которая срабатывает, только если T::ConstructorType существует
    template<typename T>
    struct get_safe_constructor_type<T, std::void_t<typename T::ConstructorType>> {
        // Если T::ConstructorType существует, возвращаем его
        using type = typename T::ConstructorType;
    };

    template<typename T>
    using get_safe_constructor_type_t = typename get_safe_constructor_type<T>::type;

}

// DIUtils.hpp (или отдельный файл для проверок)
namespace DIUtils {

    // Вспомогательный трейт для преобразования кортежа в список типов для is_constructible_v
    template <typename TTuple>
    struct tuple_to_types;

    template <typename... Args>
    struct tuple_to_types<std::tuple<Args...>> {
        using type = std::tuple<Args...>;
    };

    template <typename TTuple>
    using tuple_to_types_t = typename tuple_to_types<TTuple>::type;

    // --- ГЛАВНЫЙ ТРЕЙТ ДЛЯ ПРОВЕРКИ ---

    template<typename T, typename TResolvedTuple>
    struct SFINAE_CONSTRUCTOR_CHECKER {
        // Извлекаем список типов из кортежа
        using ResolvedArgsTuple = tuple_to_types_t<TResolvedTuple>;

        // Внутренняя структура, которая проверяет конструктор и содержит static_assert
        template<typename TType, typename TArgsTuple>
        struct Checker;

        // Специализация для проверки
        template<typename TType, typename... Args>
        struct Checker<TType, std::tuple<Args...>> {
            // Эта константа будет false, если конструктор не найден.
            static constexpr bool is_match = std::is_constructible_v<TType, Args...>;

            // Вызываем static_assert с подробным сообщением
            // ВНИМАНИЕ: Компиляторы могут обрезать это сообщение!
            static_assert(is_match,
                "DI ERROR: Constructor mismatch for type T. "
                "The resolved arguments do NOT match any constructor of T. "
                "Resolved types: Check types and number of arguments returned by DependencyResolver."
            );
        };

        // Фактическая проверка (должна быть вызвана для TResolvedTuple)
        using Check = Checker<T, ResolvedArgsTuple>;

        // Возвращаем результат проверки конструктора
        static constexpr bool value = Check::is_match;
    };
}