#pragma once

#include <tuple>
#include <type_traits>
#include <memory>
#include <utility>
#include <functional> // Для std::ref

#include "ConstructorArgs.hpp"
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

    template <typename TTuple>
    class DependencyResolver;

    template <typename... Args>
    class DependencyResolver<std::tuple<Args...>> {
    public:
        static auto resolve(DIContainer& container) {
            return detail::_resolveDependencies<Args...>(container, std::index_sequence_for<Args...>{});
        }
    };
}