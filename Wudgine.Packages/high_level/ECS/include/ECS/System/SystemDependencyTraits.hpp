#pragma once

#include <tuple>
#include <type_traits>
#include <typeindex>
#include <functional>

#define SYSTEM_DEPENDENCIES(...) using Dependencies = std::tuple<__VA_ARGS__>;

// --- Ваши атрибуты-маркеры ---
template<typename T, bool OrderLast = false>
struct UpdateInGroup {
};

template<typename T>
struct CreateBefore {
};

template<typename T>
struct CreateAfter {
};

template<typename T>
struct UpdateBefore {
};

template<typename T>
struct UpdateAfter {
};

enum class DependencyType {
    None,
    UpdateInGroup,
    UpdateBefore,
    UpdateAfter,
    CreateBefore,
    CreateAfter,
};

namespace ECS {
    namespace detail {
        // Проверяем, UpdateInGroup ли это
        template<typename>
        struct _isUpdateInGroup : std::false_type {
        };

        template<typename T, bool B>
        struct _isUpdateInGroup<UpdateInGroup<T, B> > : std::true_type {
        };

        // Извлекаем таргет-тип из зависимости
        template<typename>
        struct _extractTargetType {
            using type = void;
        };

        template<typename T>
        struct _extractTargetType<UpdateInGroup<T> > {
            using type = T;
        };

        template<typename T, bool B>
        struct _extractTargetType<UpdateInGroup<T, B> > {
            using type = T;
        };

        template<typename T>
        struct _extractTargetType<CreateBefore<T> > {
            using type = T;
        };

        template<typename T>
        struct _extractTargetType<CreateAfter<T> > {
            using type = T;
        };

        template<typename T>
        struct _extractTargetType<UpdateBefore<T> > {
            using type = T;
        };

        template<typename T>
        struct _extractTargetType<UpdateAfter<T> > {
            using type = T;
        };

        // Определяем тип зависимости
        template<typename>
        struct _getDependencyType {
            static constexpr DependencyType value = DependencyType::None;
        };

        template<typename T, bool B>
        struct _getDependencyType<UpdateInGroup<T, B> > {
            static constexpr DependencyType value = DependencyType::UpdateInGroup;
        };

        template<typename T>
        struct _getDependencyType<CreateBefore<T> > {
            static constexpr DependencyType value = DependencyType::CreateBefore;
        };

        template<typename T>
        struct _getDependencyType<CreateAfter<T> > {
            static constexpr DependencyType value = DependencyType::CreateAfter;
        };

        template<typename T>
        struct _getDependencyType<UpdateBefore<T> > {
            static constexpr DependencyType value = DependencyType::UpdateBefore;
        };

        template<typename T>
        struct _getDependencyType<UpdateAfter<T> > {
            static constexpr DependencyType value = DependencyType::UpdateAfter;
        };

        // Вспомогательный класс для проверки наличия `Dependencies`
        template<typename, typename = void>
        struct _hasDependencies : std::false_type {
        };

        template<typename T>
        struct _hasDependencies<T, std::void_t<typename T::Dependencies> > : std::true_type {
        };

        template<typename, typename = void>
        struct _hasDependenciesWithArgsWrapper : std::false_type {
        };
        template<typename T>
        struct _hasDependenciesWithArgsWrapper<T, std::void_t<typename T::Dependencies::args> > : std::true_type {
        };

        // Рекурсивный шаблон для итерации по кортежу
        template<typename Tuple, size_t I>
        static void _forEachDependencyHelper(const std::function<void(std::type_index, DependencyType)> &callback) {
            if constexpr (I < std::tuple_size_v<Tuple>) {
                using Dependency = std::tuple_element_t<I, Tuple>;

                if constexpr (_isUpdateInGroup<Dependency>::value) {
                    callback(std::type_index(typeid(typename _extractTargetType<Dependency>::type)),
                             DependencyType::UpdateInGroup);
                    // } else if constexpr (_isExclude<Dependency>::value) {
                    // Игнорируем Exclude для сортировки, т.к. он не является зависимостью
                } else {
                    callback(std::type_index(typeid(typename _extractTargetType<Dependency>::type)),
                             _getDependencyType<Dependency>::value);
                }

                _forEachDependencyHelper<Tuple, I + 1>(callback);
            }
        }

        template<typename Tuple, size_t I>
        static std::type_index _getGroupTypeHelper() {
            if constexpr (I < std::tuple_size_v<Tuple>) {
                using Curr = std::tuple_element_t<I, Tuple>;
                if constexpr (_isUpdateInGroup<Curr>::value) {
                    return std::type_index(typeid(typename _extractTargetType<Curr>::type));
                } else {
                    return _getGroupTypeHelper<Tuple, I + 1>();
                }
            } else {
                return std::type_index(typeid(void));
            }
        }
    }


    // Основной трейт, который вытаскивает зависимости из TSystem::Dependencies
    template<typename TSystem>
    struct SystemDependencyTraits {
        // 1) Какая группа (UpdateInGroup) указана, или void
        static std::type_index GetGroupType() {
            if constexpr (detail::_hasDependenciesWithArgsWrapper<TSystem>::value) {
                using D = typename TSystem::Dependencies::args;
                return detail::_getGroupTypeHelper<D, 0>();
            } else if constexpr (detail::_hasDependencies<TSystem>::value) {
                using D = typename TSystem::Dependencies;
                return detail::_getGroupTypeHelper<D, 0>();
            } else {
                return std::type_index(typeid(void));
            }
        }

        // Вызывает лямбду для каждой зависимости (похоже на то, что мы делали раньше)
        template<typename Func>
        static void ForEachDependency(const Func &callback) {
            if constexpr (detail::_hasDependenciesWithArgsWrapper<TSystem>::value) {
                using Dependencies = typename TSystem::Dependencies::args;
                detail::_forEachDependencyHelper<Dependencies, 0>(callback);
            } else if constexpr (detail::_hasDependencies<TSystem>::value) {
                using Dependencies = typename TSystem::Dependencies;
                detail::_forEachDependencyHelper<Dependencies, 0>(callback);
            }
        }
    };
}
