//#pragma once
//
//#include "DIContainer.hpp"
//#include <functional>
//#include <tuple>
//#include <utility>
//
//namespace DI {
//    class DIContainer;
//
//    class iMethodResolver {
//    public:
//        virtual ~iMethodResolver() = default;
//
//        template<typename T, typename TFunc, typename... TArgs>
//        static void invoke(DIContainer& container, T& object, TFunc func, TArgs&&... args) {
//            using ArgsTuple = std::tuple<TArgs...>;
//            _invoke(container, object, func, std::make_index_sequence<std::tuple_size_v<ArgsTuple>>{}, std::forward<TArgs>(args)...);
//        }
//
//    protected:
//        template<typename T, typename TFunc, typename... TArgs, size_t... Is>
//        static void _invoke(DIContainer& container, T& object, TFunc func, std::index_sequence<Is...>, TArgs&&... args) {
//            // Предполагаем, что аргументы метода уже разрешены или не требуют разрешения
//            (object.*func)(std::forward<TArgs>(args)...);
//        }
//    };
//}