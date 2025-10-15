//#pragma once
//
//#include <tuple>
//#include <type_traits>
//#include "DIContainer.hpp"
//#include "ConstructorArgs.hpp"
//
//namespace DI {
//    class DIContainer;
//
//    class ConstructorResolver {
//    public:
//        template <typename T, typename ArgsTuple, std::size_t... Is>
//        static bool CheckDependencies(DIContainer* container, std::index_sequence<Is...>) {
//            bool allResolved = true;
//            ([&]() {
//                using ArgType = std::decay_t<typename std::tuple_element<Is, ArgsTuple>::type>;
//                if (container->ResolveRaw<ArgType>() == nullptr) {
//                    DEBUG::Error("ERROR: Missing dependency for " << typeid(T).name()
//                                   << ": " << typeid(ArgType).name());
//                    allResolved = false;
//                }
//            }(), ...);
//            return allResolved;
//        }
//
//        template <typename T>
//        static bool CheckDependencies(DIContainer* container) {
//            using ArgsTuple = typename ConstructorArgs<T>::type;
//
//            if constexpr (std::tuple_size_v<ArgsTuple> == 0) {
//                return true;
//            } else {
//                return CheckDependencies<T, ArgsTuple>(container, std::make_index_sequence<std::tuple_size_v<ArgsTuple>>{});
//            }
//        }
//
//        template <typename T>
//        static std::shared_ptr<T> ResolveAndConstruct(DIContainer* container) {
//            using ArgsTuple = typename ConstructorArgs<T>::type;
//
//            if constexpr (std::tuple_size_v<ArgsTuple> == 0) {
//                static_assert(std::is_default_constructible_v<T>,
//                              "DI->ERROR: Class T does not have a CONSTRUCTOR_ARGS macro defined or requires arguments, but the macro is missing.");
//                return std::make_shared<T>();
//            } else {
//                if (!CheckDependencies<T>(container)) {
//                    return nullptr;
//                }
//                return _resolveAndConstructHelper<T, ArgsTuple>(container, std::make_index_sequence<std::tuple_size_v<ArgsTuple>>{});
//            }
//        }
//
//    private:
//        template <typename T, typename ArgsTuple, std::size_t... Is>
//        static std::shared_ptr<T> _resolveAndConstructHelper(DIContainer* container, std::index_sequence<Is...>) {
//            auto resolvedDependencies = std::forward_as_tuple(
//                container->Resolve<typename std::tuple_element<Is, ArgsTuple>::type>()...
//            );
//
//            return std::apply([&](auto&&... args) {
//                return std::make_shared<T>(std::forward<decltype(args)>(args)...);
//            }, resolvedDependencies);
//        }
//    };
//}