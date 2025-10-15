#pragma once

#include <tuple>
#include <type_traits>
#include <memory>
#include <utility>
#include <functional> // Для std::ref

#include "ConstructorArgs.hpp"
#include "DIUtils.hpp"
#include "Debug/Debug.hpp"


namespace Wu::DI {
    class DIContainer;

    namespace detail {
        template <typename T, typename TContainer>
        auto _getDependency(TContainer& container) -> decltype(auto) {
            if constexpr (std::is_reference_v<T>) {
                using NonRefType = std::remove_reference_t<T>;
                // Возвращаем std::ref, который будет обработан в DIContainer.hpp.
                return std::ref(*container.template get<NonRefType>());
            }
            else if constexpr (std::is_pointer_v<T>) {
                using NonPtrType = std::remove_pointer_t<T>;
                return container.template get<NonPtrType>().get();
            }
            else {
                return container.template get<T>();
            }
        }

        template <typename... Args, std::size_t... I>
        auto _resolveDependencies(DIContainer& container, std::index_sequence<I...>) {
            return std::make_tuple(_getDependency<std::tuple_element_t<I, std::tuple<Args...>>>(container)...);
        }
    }

    template <typename TConfigArgs>
    class DependencyResolver;

    template <typename... Args>
    class DependencyResolver<std::tuple<Args...>> {
    private:
        using TConfigArgs = std::tuple<Args...>;

        // Вспомогательный метод, который выполняет фактическое разрешение
        static auto _do_resolve(DIContainer& container) {
            return detail::_resolveDependencies<Args...>(container, std::index_sequence_for<Args...>{});
        }

    public:
        // 1. Старый метод (разрешает все)
        static auto resolve(DIContainer& container) {
            return _do_resolve(container);
        }

        // 2. НОВЫЙ МЕТОД: Разрешение с фильтрацией
        template <typename TExtraArgsTuple>
        static auto resolve_filtered(DIContainer& container) {

            // 1. Фильтрация: Получаем новый кортеж, исключая типы из TExtraArgsTuple
            using TFilteredArgs = DIUtils::filter_tuple_t<TConfigArgs, TExtraArgsTuple>;

            // 2. Вызываем резолвер для отфильтрованного кортежа типов
            // (Нужно временно инстанцировать резолвер для TFilteredArgs)
            return DependencyResolver<TFilteredArgs>::resolve(container);
        }
    };
}