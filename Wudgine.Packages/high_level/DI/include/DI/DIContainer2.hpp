//#pragma once
//
//#include <typeinfo>
//#include <cassert>
//#include <memory>
//#include <map>
//#include <typeindex>
//#include <string>
//#include <stdexcept>
//#include <any>
//#include <utility>
//#include <functional> // Для std::reference_wrapper
//#include <tuple>
//#include <type_traits>
//
//#include "ConstructorArgs.hpp"
//#include "Debug/Debug.hpp"
//#include "DI/DependencyResolver.hpp"
//#include <typeinfo>
//
//#ifdef __GNUG__
//#include <cstdlib>
//#include <memory>
//#include <cxxabi.h>
//
//#endif
//
//namespace DI {
//
//    template<typename T>
//    struct OpaqueHandle {
//        T handle;
//    };
//
//#ifdef __GNUG__
//
//    static std::string demangle2(const char* name) {
//        int status = -1;
//        std::unique_ptr<char, void(*)(void*)> res {
//                abi::__cxa_demangle(name, nullptr, nullptr, &status),
//                std::free
//        };
//        return (status == 0) ? res.get() : name;
//    }
//#else
//    static std::string demangle2(const char* name) {
//    return name; // fallback: no demangling
//}
//#endif
//    // Вспомогательный шаблон для извлечения сырого значения из оберток.
//    namespace detail {
//        // Базовый случай для обычных типов
//        template <typename T>
//        T&& unwrap_impl(T&& t) {
//            return std::forward<T>(t);
//        }
//
//        // Перегрузка для std::reference_wrapper
//        template <typename T>
//        T& unwrap_impl(std::reference_wrapper<T> ref) {
//            return ref.get();
//        }
//
//        // 💡 ИСПРАВЛЕНИЕ: Перегрузка для std::shared_ptr
//        template <typename T>
//        T& unwrap_impl(const std::shared_ptr<T>& sharedPtr) {
//            if (!sharedPtr) {
//                DEBUG::Throw("Dependency is a nullptr shared_ptr!");
//            }
//            return *sharedPtr;
//        }
//    }
//
//    class DIContainer final : public std::enable_shared_from_this<DIContainer> {
//    private:
//        std::map<std::type_index, std::any> _singletons;
//
//        template <typename T>
//        static std::string type_name() {
//            return demangle2(typeid(T).name());
//        }
//
//        // Вспомогательный метод для получения сырого значения из std::any
//        template<typename T>
//        auto get_unwrapped() const -> decltype(auto) {
//            auto it = _singletons.find(std::type_index(typeid(T)));
//            if (it != _singletons.end()) {
//                // ✅ ИСПРАВЛЕНИЕ: Используем unwrapped_impl для корректного извлечения значения
//                if (auto* shared_ptr_ptr = std::any_cast<std::shared_ptr<T>>(&it->second)) {
//                    return detail::unwrap_impl(*shared_ptr_ptr);
//                } else if (auto* ref_ptr = std::any_cast<std::reference_wrapper<T>>(&it->second)) {
//                    return detail::unwrap_impl(*ref_ptr);
//                } else {
//                    DEBUG::Throw("ERROR: Mismatched type registration for " + type_name<T>());
//                }
//            }
//            DEBUG::Throw("No instance registered for type: " + type_name<T>());
//            // Эта строка не будет достигнута, но нужна для некоторых компиляторов.
//        }
//
//    public:
//        static std::shared_ptr<Wu::DI::DIContainer> _containerInstance;
//
//        static std::shared_ptr<Wu::DI::DIContainer> GetShared() {
//            if (_containerInstance == nullptr) {
//                _containerInstance = std::make_shared<Wu::DI::DIContainer>();
//            }
//            return _containerInstance;
//        }
//
//        static std::shared_ptr<DIContainer> Create() {
//            auto container = std::make_shared<DIContainer>();
//            container->registerSingleton(container);
//            return container;
//        }
//
//        DIContainer() {
//        };
//        ~DIContainer() = default;
//
//        std::string ContentToString() {
//            std::stringstream ss;
//            ss << "DIContainer contents (" << _singletons.size() << " singletons):\n";
//            for (const auto& pair : _singletons) {
//                ss << "- Type: " << demangle2(pair.first.name()) << "\n";
//            }
//            return ss.str();
//        }
//
//
//
//        template<typename TConcrete, typename... TBaseClasses, typename... TExtraArgs>
//        std::shared_ptr<TConcrete> registerPolymorphicSingleton(TExtraArgs&&... extraArgs) {
//            auto newInstance = registerSingleton<TConcrete>(std::forward<TExtraArgs>(extraArgs)...);
//
//            // Если указаны базовые классы, регистрируем их
//            if constexpr (sizeof...(TBaseClasses) > 0) {
//                registerInstanceInternal<TConcrete, TBaseClasses...>(newInstance);
//            }
//
//            return newInstance;
//        }
//
//        template <typename T, typename... TExtraArgs>
//        std::shared_ptr<T> ResolveAndConstruct(TExtraArgs&&... extraArgs) {
//            auto deps = DependencyResolver<typename ConstructorArgs<T>::type>::resolve(*this);
//            auto finalArgs = std::tuple_cat(std::move(deps), std::forward_as_tuple(std::forward<TExtraArgs>(extraArgs)...));
//
//            return std::apply(
//                    [](auto&&... a) {
//                        return std::make_shared<T>(std::forward<decltype(a)>(a)...);
//                    },
//                    finalArgs
//            );
//        }
//
//        template<typename T>
//        std::shared_ptr<T> registerSingleton() {
//            return registerSingleton<T>(ResolveAndConstruct<T>());
//        }
//
//        template<typename T>
//        std::shared_ptr<T> registerSingleton(std::shared_ptr<T> instance) {
//            if (_singletons.count(std::type_index(typeid(T)))) {
//                DEBUG::Throw("ERROR: Singleton already registered for type " + type_name<T>());
//            }
//            _singletons[std::type_index(typeid(T))] = instance;
//            return instance;
//        }
//
////        template<typename TObject>
////        DIContainer& registerSingleton(TObject& instance) {
////            if (_singletons.count(std::type_index(typeid(TObject)))) {
////                DEBUG::Throw("ERROR: Singleton already registered for type " + type_name<TObject>());
////            }
////            _singletons[std::type_index(typeid(TObject))] = std::ref(instance);
////            return *this;
////        }
//
//
//
//        template<typename T>
//        std::shared_ptr<T> get() const {
//            auto it = _singletons.find(std::type_index(typeid(T)));
//            if (it != _singletons.end()) {
//                auto* ptr = std::any_cast<std::shared_ptr<T>>(&it->second);
//                if (ptr) {
//                    return *ptr;
//                }
//                DEBUG::Throw("ERROR: Mismatched type registration: expected shared_ptr but found a reference for " + type_name<T>());
//            }
//            DEBUG::Throw("No instance registered for type: " + type_name<T>());
//            return nullptr;
//        }
//
//
////        template<typename T>
////        std::shared_ptr<T> get() {
////            // Попытка получить полный тип (обычный путь)
////            auto it = _singletons.find(std::type_index(typeid(T)));
////            if (it != _singletons.end()) {
////                return std::any_cast<std::shared_ptr<T>>(it->second);
////            }
////
////            // ВТОРАЯ ПОПЫТКА: Получить непрозрачный тип
////            using OpaqueType = std::decay_t<std::remove_pointer_t<T>>*;
////            auto opaque_it = _singletons.find(std::type_index(typeid(OpaqueType)));
////            if (opaque_it != _singletons.end()) {
////                // Если тип найден, возвращаем его
////                return *std::any_cast<std::shared_ptr<OpaqueType>>(&opaque_it->second);
////            }
////
////            throw std::out_of_range("No instance registered for type");
////        }
//
////        template<typename T>
////        T& getRef() const {
////            auto it = _singletons.find(std::type_index(typeid(T)));
////            if (it != _singletons.end()) {
////                auto* ptr = std::any_cast<std::reference_wrapper<T>>(&it->second);
////                if (ptr) {
////                    return ptr->get();
////                }
////                DEBUG::Throw("ERROR: Mismatched type registration: expected a reference but found shared_ptr for " + std::string(typeid(T).name()));
////            }
////            DEBUG::Throw("No instance registered by reference for type: " + type_name<T>());
////        }
//
//        template<typename T, typename... TExtraArgs>
//        std::shared_ptr<T> getOrCreate(TExtraArgs&&... extraArgs) {
//            auto it = _singletons.find(std::type_index(typeid(T)));
//            if (it != _singletons.end()) {
//                auto* ptr = std::any_cast<std::shared_ptr<T>>(&it->second);
//                if (ptr) {
//                    return *ptr;
//                }
//                DEBUG::Throw("ERROR: Mismatched type registration: expected shared_ptr but found a reference for " + type_name<T>());
//            }
//
//            return registerSingleton<T>(ResolveAndConstruct<T>(extraArgs...));
//        }
//
//    private:
//        template<typename T, typename... TExtraArgs>
//        std::shared_ptr<T> resolveAndRegister(TExtraArgs&&... extraArgs) {
//            auto newInstance = DependencyResolver::ResolveAndConstruct<T>(this->shared_from_this(), std::forward<TExtraArgs>(extraArgs)...);
//            _singletons[std::type_index(typeid(T))] = newInstance;
//            return newInstance;
//        }
//
//        // Вспомогательный рекурсивный метод для регистрации для всех базовых классов
//        template<typename TConcrete, typename TCurrentBase, typename... TRemainingBases>
//        void registerInstanceInternal(const std::shared_ptr<TConcrete>& instance) {
//            static_assert(std::is_base_of_v<TCurrentBase, TConcrete>, "TConcrete must inherit from TCurrentBase");
//            _singletons[std::type_index(typeid(TCurrentBase))] = instance;
//
//            // Рекурсивный вызов для оставшихся базовых классов
//            if constexpr (sizeof...(TRemainingBases) > 0) {
//                registerInstanceInternal<TConcrete, TRemainingBases...>(instance);
//            }
//        }
//    };
//}