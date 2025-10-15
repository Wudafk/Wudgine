//#pragma once
//
//#include <tuple>
//#include <utility>
//#include <type_traits>
//#include "DIContainer.hpp"
//#include "ConstructorArgs.hpp"
//
//namespace DI {
//    class DIContainer;
//
//    class iConstructorResolver {
//    public:
//        virtual ~iConstructorResolver() = default;
//
//        template<typename T>
//        static auto resolve(DIContainer& container) {
//            using ArgsTuple = typename ConstructorArgs<T>::type;
//
//            if constexpr (std::tuple_size_v<ArgsTuple> == 0) {
//                return std::tuple<>();
//            } else {
//                return _resolveDependencies<T, ArgsTuple>(container, std::make_index_sequence<std::tuple_size_v<ArgsTuple>>{});
//            }
//        }
//
//    protected:
//        template <typename T, typename ArgsTuple, std::size_t... Is>
//        static auto _resolveDependencies(DIContainer& container, std::index_sequence<Is...>) {
//            // Создаем кортеж, разрешая каждую зависимость по очереди.
//            // Используется std::forward_as_tuple для сохранения семантики ссылок.
//            return std::forward_as_tuple(
//                container.Resolve<typename std::tuple_element<Is, ArgsTuple>::type>()...
//            );
//        }
//    };
//}