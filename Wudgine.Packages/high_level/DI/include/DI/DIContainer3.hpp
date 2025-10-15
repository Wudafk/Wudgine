#pragma once

#include <typeinfo>
#include <cassert>
#include <memory>
#include <map>
#include <typeindex>
#include <string>
#include <stdexcept>
#include <any>
#include <utility>
#include <functional>
#include <tuple>
#include <type_traits>
#include <sstream>

#include "ConstructorArgs.hpp"
#include "Debug/Debug.hpp"
#include "DI/DependencyResolver.hpp"
#include <typeinfo>

#include "DIUtils.hpp"

#ifdef __GNUG__

#include <cstdlib>
#include <memory>
#include <cxxabi.h>

#endif

namespace Wu::DI {
    template<typename T>
    struct OpaqueHandle {
        T handle;
    };

#ifdef __GNUG__

    static std::string demangle2(const char *name) {
        int status = -1;
        std::unique_ptr<char, void (*)(void *)> res{
            abi::__cxa_demangle(name, nullptr, nullptr, &status),
            std::free
        };
        return (status == 0) ? res.get() : name;
    }

#else
    static std::string demangle2(const char* name) {
        return name;
    }
#endif

    namespace detail {
        template<typename T>
        T &&unwrap_impl(T &&t) {
            return std::forward<T>(t);
        }

        template<typename T>
        T &unwrap_impl(std::reference_wrapper<T> ref) {
            return ref.get();
        }
    }

    template<typename T>
    static std::string type_name() {
        return demangle2(typeid(T).name());
    }

    class DIContainer final : public std::enable_shared_from_this<DIContainer> {
    private:
        static std::shared_ptr<Wu::DI::DIContainer> _containerInstance;
        std::shared_ptr<DIContainer> _parent; // Добавляем ссылку на родителя
        std::map<std::type_index, std::any> _singletons;
        std::unordered_map<std::type_index, std::unordered_map<std::string, std::any> > _keyedSingletons;

        //        template<typename T, typename... TExtraArgs>
        //        std::shared_ptr<T> _resolveAndRegister(TExtraArgs&&... extraArgs) {
        //            auto newInstance = ResolveAndConstruct<T>(this->shared_from_this(), std::forward<TExtraArgs>(extraArgs)...);
        //            _singletons[std::type_index(typeid(T))] = newInstance;
        //            return newInstance;
        //        }


        // Вспомогательный рекурсивный метод для регистрации для всех базовых классов
        template<typename TConcrete, typename TCurrentBase, typename... TRemainingBases>
        void _registerInstanceInternal(const std::shared_ptr<TConcrete> &instance) {
            static_assert(std::is_base_of_v<TCurrentBase, TConcrete>, "TConcrete must inherit from TCurrentBase");
            _singletons[std::type_index(typeid(TCurrentBase))] = std::static_pointer_cast<TCurrentBase>(instance);

            // Рекурсивный вызов для оставшихся базовых классов
            if constexpr (sizeof...(TRemainingBases) > 0) {
                _registerInstanceInternal<TConcrete, TRemainingBases...>(instance);
            }
        }

    public:
        static std::shared_ptr<Wu::DI::DIContainer> GetShared() {
            if (_containerInstance == nullptr) {
                _containerInstance = std::make_shared<Wu::DI::DIContainer>();
            }
            return _containerInstance;
        }

        std::shared_ptr<DIContainer> CreateChild() {
            auto child = std::make_shared<DIContainer>();
            child->_parent = this->shared_from_this();
            return child;
        }

        template<typename T>
        std::shared_ptr<T> Register(std::string key, std::shared_ptr<T> newInstance) {
            auto typeIt = _keyedSingletons.find(std::type_index(typeid(T)));
            if (typeIt != _keyedSingletons.end()) {
                // Карта для типа T существует, проверяем ключ
                auto keyIt = typeIt->second.find(key);
                if (keyIt != typeIt->second.end()) {
                    DEBUG::Throw("ERROR: Key '" + key + "' already registered for type " + type_name<T>());
                }
            }

            // Если ключ не найден, безопасно регистрируем новый экземпляр
            _keyedSingletons[std::type_index(typeid(T))][key] = newInstance;
            return newInstance;
        }

        template<typename T>
        std::shared_ptr<T> Register(std::shared_ptr<T> newInstance) {
            if (_singletons.count(std::type_index(typeid(T)))) {
                DEBUG::Throw("ERROR: Singleton already registered for type " + type_name<T>());
            }
            _singletons[std::type_index(typeid(T))] = newInstance;
            return newInstance;
        }

        static std::shared_ptr<DIContainer> Create() {
            auto container = std::make_shared<DIContainer>();
            container->Register(container);
            return container;
        }

        DIContainer() = default;

        DIContainer(const DIContainer &) = delete;

        DIContainer &operator=(const DIContainer &) = delete;

        std::string ContentToString() const {
            std::stringstream ss;
            ss << "DIContainer contents (" << _singletons.size() << " singletons):\n";
            for (const auto &pair: _singletons) {
                ss << "- Type: " << demangle2(pair.first.name()) << "\n";
            }
            return ss.str();
        }

        template<typename T, typename... TExtraArgs>
    std::shared_ptr<T> _resolve_and_construct_impl(std::true_type /* has_constructor_args */, TExtraArgs &&... extraArgs) {

            // ВЕТКА 1: Используем ConstructorArgs<T>::type
            using ConfigType = typename ConstructorArgs<T>::type;

            // ... (Остальная логика: DependencyResolver, tuple_cat, apply) ...
            // ... (Здесь будет ваша логика фильтрации и нормализации, использующая ConfigType) ...

            using ExtraArgsTuple = std::tuple<decltype(std::forward<TExtraArgs>(extraArgs))...>;
            using FinalArgsTuple = DIUtils::get_safe_args_type_t<ConfigType>;
            auto deps = DependencyResolver<FinalArgsTuple>::template resolve_filtered<ExtraArgsTuple>(*this);
            // ... (и т.д.) ...


            // if (!HasNoArgs) {
            static_assert(!std::is_same_v<decltype(deps), void>, "qwe");
            // }
            return std::apply(
                [](auto &&... a) {
                    return std::make_shared<T>(std::forward<decltype(a)>(a)...);
                },
                deps
            );
        }

        // --- Хелпер для случая, когда ConstructorArgs<T> НЕ СУЩЕСТВУЕТ (ПРИОРИТЕТ 2) ---
        template<typename T, typename... TExtraArgs>
        std::shared_ptr<T> _resolve_and_construct_impl(std::false_type /* has_constructor_args */, TExtraArgs &&... extraArgs) {

            // ВЕТКА 2: Проверяем T::ConstructorType::args
            using ConfigType = std::conditional_t<
                DIUtils::has_t_constructor_args_path_v<T>,
                typename T::ConstructorType::args,
                void // Ничего не найдено
            >;

            // ... (Остальная логика: DependencyResolver, tuple_cat, apply) ...
            // ... (Здесь будет ваша логика фильтрации и нормализации, использующая ConfigType) ...

            using ExtraArgsTuple = std::tuple<decltype(std::forward<TExtraArgs>(extraArgs))...>;
            using FinalArgsTuple = DIUtils::get_safe_args_type_t<ConfigType>;
            auto deps = DependencyResolver<FinalArgsTuple>::template resolve_filtered<ExtraArgsTuple>(*this);
            // ... (и т.д.) ...

            return std::apply(
                [](auto &&... a) {
                    return std::make_shared<T>(std::forward<decltype(a)>(a)...);
                },
                deps
            );
        }

        // --- Основной публичный метод (Диспетчер) ---
        template<typename T, typename... TExtraArgs>
        std::shared_ptr<T> ResolveAndConstruct(TExtraArgs &&... extraArgs) {

            // Диспетчеризация (теперь ResolveAndConstruct очень прост!)
            return _resolve_and_construct_impl<T>(
                // Передаем std::true_type или std::false_type, чтобы выбрать правильную перегрузку
                typename DIUtils::has_constructor_args<T>::type{},
                std::forward<TExtraArgs>(extraArgs)...
            );
        }

        // template<typename T, typename... TExtraArgs>
        // std::shared_ptr<T> ResolveAndConstruct(TExtraArgs &&... extraArgs) {
        //     // 1. Каскадный выбор типа-конфигурации (ConfigType).
        //     // Приоритет: T::ConstructorType > ConstructorArgs<T>::type
        //     using TArgsPathType = DIUtils::get_t_constructor_args_safe_t<T>;
        //
        //
        //     // 2. Каскадный выбор типа-конфигурации (ConfigType).
        //     using ConfigType = std::conditional_t<
        //
        //         // ПРИОРИТЕТ 1: T::ConstructorType::args существует (т.е., TArgsPathType != void)?
        //         !std::is_same_v<TArgsPathType, void>,
        //
        //         // ВЕТКА 1.1: Выбираем TArgsPathType (который является готовым кортежем ::args)
        //         TArgsPathType,
        //
        //         // ВЕТКА 1.2: Если T::ConstructorType::args нет, переходим к следующему приоритету.
        //         std::conditional_t<
        //             // ПРИОРИТЕТ 2: ConstructorArgs<T>::type существует?
        //             DIUtils::has_constructor_args_v<T>,
        //
        //             // ВЕТКА 2.1: Выбираем ConstructorArgs<T>::type (это может быть обертка)
        //             typename ConstructorArgs<T>::type,
        //
        //             // ВЕТКА 2.2: Если ничего не найдено, используем void как маркер.
        //             void
        //         >
        //     >;
        //
        //     // 2. Безопасное извлечение кортежа аргументов.
        //     using FinalArgsTuple = DIUtils::get_safe_args_type_t<ConfigType>;
        //
        //     using ExtraArgsTuple = std::tuple<decltype(std::forward<TExtraArgs>(extraArgs))...>;
        //
        //     // auto deps = DependencyResolver<typename ConstructorArgs<T>::type>::resolve(*this);
        //     auto deps = DependencyResolver<FinalArgsTuple>::template resolve_filtered<ExtraArgsTuple>(*this);
        //
        //     auto finalArgs = deps;//std::tuple_cat(std::move(deps), std::forward_as_tuple(std::forward<TExtraArgs>(extraArgs)...));
        //
        //     // --- БЛОК СТАТИЧЕСКОЙ ПРОВЕРКИ ---
        //
        //     // 1. Проверяем, пуст ли итоговый кортеж аргументов
        //     constexpr bool HasNoArgs = std::tuple_size_v<FinalArgsTuple> == 0;
        //
        //     // 2. static_assert для случая, когда аргументы требуются, но не найдены
        //     static_assert(
        //         !HasNoArgs || std::is_default_constructible_v<T>,
        //         "Type 'T' requires constructor arguments, but neither a default constructor "
        //         "was found nor were dependencies configured (missing T::ConstructorType::args or ConstructorArgs<T>)."
        //     );
        //
        //     using FinalArgsTuple2 = DIUtils::get_safe_args_type_t<ConfigType>;
        //
        //     // 3. ПРАВИЛЬНАЯ ПРОВЕРКА: Конструируем ли мы T из элементов finalArgs?
        //     static_assert(
        //         // Используем наш новый трейт для безопасной проверки
        //         detail::is_tuple_constructible_v<T, FinalArgsTuple2>,
        //         "Type 'T' cannot be constructed with the resolved dependencies and extra arguments."
        //     );
        //
        //     // --- КОНЕЦ БЛОКА ПРОВЕРКИ ---
        //
        //     if (!HasNoArgs) {
        //     static_assert(!std::is_same_v<decltype(finalArgs), decltype(finalArgs)>, "qwe");
        //     }
        //
        //     return std::apply(
        //         [](auto &&... a) {
        //             return std::make_shared<T>(std::forward<decltype(a)>(a)...);
        //         },
        //         finalArgs
        //     );
        // }

        template<typename T, typename... TExtraArgs>
        std::shared_ptr<T> Create(std::string key, TExtraArgs &&... extraArgs) {
            _w();

            auto it = _singletons.find(std::type_index(typeid(T)));
            if (it != _singletons.end()) {
                auto *ptr = std::any_cast<std::shared_ptr<T> >(&it->second);
                if (ptr) {
                    return *ptr;
                }
                DEBUG::Throw("ERROR: Mismatched type registration: expected shared_ptr but found a reference for " +
                             demangle2(typeid(T).name()));
            }
            return Register<T>(key, ResolveAndConstruct<T>(std::forward<TExtraArgs>(extraArgs)...));
        }

        template<typename T, typename... TExtraArgs>
        std::shared_ptr<T> Create(TExtraArgs &&... extraArgs) {
            _w();

            auto it = _singletons.find(std::type_index(typeid(T)));
            if (it != _singletons.end()) {
                auto *ptr = std::any_cast<std::shared_ptr<T> >(&it->second);
                if (ptr) {
                    return *ptr;
                }
                DEBUG::Throw("ERROR: Mismatched type registration: expected shared_ptr but found a reference for " +
                             demangle2(typeid(T).name()));
            }
            return Register<T>(ResolveAndConstruct<T>(std::forward<TExtraArgs>(extraArgs)...));
        }

        template<typename TConcrete, typename... TBaseClasses, typename... TExtraArgs>
        std::shared_ptr<TConcrete> CreatePolymorphic(TExtraArgs &&... extraArgs) {
            auto newInstance = Create<TConcrete>(std::forward<TExtraArgs>(extraArgs)...);

            // Если указаны базовые классы, регистрируем их
            if constexpr (sizeof...(TBaseClasses) > 0) {
                _registerInstanceInternal<TConcrete, TBaseClasses...>(newInstance);
            }

            return newInstance;
        }

        // template<typename T>
        // std::shared_ptr<T> get() const {
        //     auto it = _singletons.find(std::type_index(typeid(T)));
        //     if (it != _singletons.end()) {
        //         auto *ptr = std::any_cast<std::shared_ptr<T>>(&it->second);
        //         if (ptr) {
        //             return *ptr;
        //         }
        //         DEBUG::Throw("ERROR: Mismatched type registration: expected shared_ptr but found a reference for " +
        //                      demangle2(typeid(T).name()));
        //     }
        //     DEBUG::Throw("No instance registered for type: " + demangle2(typeid(T).name()));
        //     return nullptr;
        // }

        template<typename T>
        std::shared_ptr<T> get(std::string key) const {
            auto typeIt = _keyedSingletons.find(std::type_index(typeid(T)));
            if (typeIt != _keyedSingletons.end()) {
                auto keyIt = typeIt->second.find(key);
                if (keyIt != typeIt->second.end()) {
                    auto *ptr = std::any_cast<std::shared_ptr<T> >(&keyIt->second);
                    if (ptr) {
                        return *ptr;
                    }
                    DEBUG::Throw(
                        "ERROR: Mismatched type registration: expected shared_ptr but found a reference for " +
                        demangle2(typeid(T).name()));
                }
            }

            // 2. Если не найдено, ищем у родителя
            if (_parent) {
                return _parent->get<T>(key);
            }

            DEBUG::Throw(
                "No instance registered for type '" + demangle2(typeid(T).name()) + "' with key '" + key + "'");
            return nullptr;
        }

        // Измененный метод get() для разрешения зависимостей из родительского контейнера
        template<typename T>
        std::shared_ptr<T> get() const {
            // 1. Ищем в текущем контейнере
            auto it = _singletons.find(std::type_index(typeid(T)));
            if (it != _singletons.end()) {
                return std::any_cast<std::shared_ptr<T> >(it->second);
            }

            // 2. Если не найдено, ищем у родителя
            if (_parent) {
                return _parent->get<T>();
            }

            // 3. Если нигде не найдено
            DEBUG::Throw("No instance registered for type: " + demangle2(typeid(T).name()));
            return nullptr;
        }

        template<typename T, typename... TExtraArgs>
        std::shared_ptr<T> getOrCreate(TExtraArgs &&... extraArgs) {
            auto it = _singletons.find(std::type_index(typeid(T)));
            if (it != _singletons.end()) {
                auto *ptr = std::any_cast<std::shared_ptr<T> >(&it->second);
                if (ptr) {
                    return *ptr;
                }
                DEBUG::Throw(
                    "ERROR: Mismatched type registration: expected shared_ptr but found a reference for " + type_name<
                        T>());
            }

            if (_parent) {
                return _parent->getOrCreate<T>(std::forward<TExtraArgs>(extraArgs)...);
            }

            return Create<T>(extraArgs...);
        }

        void Clear() {
            _singletons.clear();
            _keyedSingletons.clear();
        }

        template<typename T>
        void Unregister() {
            _singletons.erase(std::type_index(typeid(T)));
        }

        // A method to unregister a keyed singleton
        template<typename T>
        void Unregister(const std::string &key) {
            auto typeIt = _keyedSingletons.find(std::type_index(typeid(T)));
            if (typeIt != _keyedSingletons.end()) {
                typeIt->second.erase(key);
            }
        }
    };
}
