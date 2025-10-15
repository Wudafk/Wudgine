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
        std::shared_ptr<T> ResolveAndConstruct(TExtraArgs &&... extraArgs) {
            // auto deps = DependencyResolver<typename ConstructorArgs<T>::type>::resolve(*this);
            // auto deps = DependencyResolver<typename T::ConstructorType>::resolve(*this);

            // 1. Определение типа аргументов для резолвера
            using TConfigType = DIUtils::get_safe_constructor_type_t<T>;

            // 2. Условное определение TResolverArgs:
            using TResolverArgs = std::conditional_t<
                // ПЕРВЫЙ УРОВЕНЬ: Проверка на void (безопасно, т.к. TConfigType теперь всегда корректен)
                std::is_same_v<TConfigType, void>,

                // Ветка 1: Если void, используем пустой кортеж
                std::tuple<>,

                // Ветка 2: TConfigType не void. Безопасно извлекаем ::args.
                // DIUtils::get_args_member_safe_t<TConfigType> защищает от случая,
                // когда TConfigType не имеет члена ::args.
                DIUtils::get_args_member_safe_t<TConfigType>
            >;

            // 2. Разрешение зависимостей (deps)
            // Если TResolverArgs = std::tuple<>, deps будет пустым кортежем.
            auto deps = DependencyResolver<TResolverArgs>::resolve(*this);


            auto finalArgs = std::tuple_cat(std::move(deps),
                                            std::forward_as_tuple(std::forward<TExtraArgs>(extraArgs)...));

            [[maybe_unused]]
            static constexpr bool _check_result = DIUtils::SFINAE_CONSTRUCTOR_CHECKER<T, decltype(finalArgs)>::value;

            return std::apply(
                [](auto &&... a) {
                    return std::make_shared<T>(std::forward<decltype(a)>(a)...);
                },
                finalArgs
            );
        }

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
