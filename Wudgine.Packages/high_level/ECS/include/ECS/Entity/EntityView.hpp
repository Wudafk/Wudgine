#pragma once

#include <entt/entt.hpp>
#include <tuple>
#include <type_traits>
#include <utility>
#include "EntityQueryFilter.hpp" // Ваш файл с With, Exclude, Any, Tag...
#include "EntityRef.hpp"

namespace ECS {
    namespace detail {
        template<typename TWithTuple, typename TExcludeTuple>
        struct ViewFactory;

        template<typename... TWith, typename... TExclude>
        struct ViewFactory<std::tuple<TWith...>, std::tuple<TExclude...> > {
            static auto create(entt::registry &registry) {
                return registry.view<TWith...>(entt::exclude<TExclude...>);
            }
        };

        // Вызывает any_of для набора типов из кортежа
        template<typename TAnyTuple>
        struct AnyOfChecker;

        template<typename... TAny>
        struct AnyOfChecker<std::tuple<TAny...> > {
            static bool check(entt::registry &registry, entt::entity entity) {
                if constexpr (sizeof...(TAny) == 0) {
                    return true; // Если Any не задан, проверка всегда успешна
                } else {
                    return registry.any_of<TAny...>(entity);
                }
            }
        };

        // Вызывает all_of для набора типов из кортежа (для Tag)
        template<typename TTagTuple>
        struct AllOfChecker;

        template<typename... TTag>
        struct AllOfChecker<std::tuple<TTag...> > {
            static bool check(entt::registry &registry, entt::entity entity) {
                if constexpr (sizeof...(TTag) == 0) {
                    return true; // Если Tag не задан, проверка всегда успешна
                } else {
                    return registry.all_of<TTag...>(entity);
                }
            }
        };

        // Новый хелпер для проверки, соответствует ли одна сущность фильтру
        template<typename TWithTuple, typename TExcludeTuple, typename TAnyTuple, typename TTagTuple>
        struct FilterChecker {
            static bool check(entt::registry &registry, entt::entity entity) {
                if (!registry.valid(entity)) {
                    return false;
                }

                // Распаковываем кортежи типов для all_of/any_of
                const bool with_check = std::apply([&](auto... types) {
                    // ИСПРАВЛЕНИЕ: Просто используем decltype(types)...
                    if constexpr (sizeof...(types) == 0) return true;
                    else return registry.all_of<decltype(types)...>(entity);
                }, TWithTuple{});

                if (!with_check) return false;

                const bool exclude_check = std::apply([&](auto... types) {
                    // ИСПРАВЛЕНИЕ: Просто используем decltype(types)...
                    if constexpr (sizeof...(types) == 0) return true;
                    else return !registry.any_of<decltype(types)...>(entity);
                }, TExcludeTuple{});

                if (!exclude_check) return false;

                // Эти хелперы уже были правильными
                const bool any_check = AnyOfChecker<TAnyTuple>::check(registry, entity);
                if (!any_check) return false;

                const bool tag_check = AllOfChecker<TTagTuple>::check(registry, entity);
                if (!tag_check) return false;

                return true;
            }
        };

        // Формирует std::tuple из entity и ее компонентов
        template<typename TWithTuple>
        struct TupleGetter;

        template<typename... TWith>
        struct TupleGetter<std::tuple<TWith...> > {
            static auto get(entt::registry &registry, entt::entity entity) {
                // Создаем кортеж с entity по значению
                auto entity_tuple = std::make_tuple(entity);
                // Создаем кортеж со ссылками на компоненты
                auto components_tuple = std::tie(registry.get<TWith>(entity)...);
                // Объединяем их в один кортеж: std::tuple<entt::entity, TWith&...>
                return std::tuple_cat(std::move(entity_tuple), std::move(components_tuple));
            }
        };
    } // namespace detail

    template<
        typename TView,
        typename TWithTuple,
        typename TAnyTuple,
        typename TTagTuple>
    class FilteredViewIterator {
    private:
        entt::registry *m_registry;
        typename TView::iterator m_it;
        typename TView::iterator m_end;

        void seek_to_valid_entity() {
            while (m_it != m_end) {
                entt::entity entity = *m_it;

                // Используем хелперы для масштабируемой проверки
                const bool any_check = detail::AnyOfChecker<TAnyTuple>::check(*m_registry, entity);
                const bool tag_check = detail::AllOfChecker<TTagTuple>::check(*m_registry, entity);

                if (any_check && tag_check) {
                    return; // Нашли валидную сущность
                }
                ++m_it; // Ищем дальше
            }
        }

    public:
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = decltype(detail::TupleGetter<TWithTuple>::get(std::declval<entt::registry &>(), entt::null));
        using pointer = void;
        using reference = value_type;

        FilteredViewIterator(entt::registry *reg, typename TView::iterator it, typename TView::iterator end)
            : m_registry(reg), m_it(it), m_end(end) {
            seek_to_valid_entity();
        }

        reference operator*() const {
            return detail::TupleGetter<TWithTuple>::get(*m_registry, *m_it);
        }

        FilteredViewIterator &operator++() {
            ++m_it;
            seek_to_valid_entity();
            return *this;
        }

        // Post-increment
        FilteredViewIterator operator++(int) {
            FilteredViewIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const FilteredViewIterator &other) const { return m_it == other.m_it; };
        bool operator!=(const FilteredViewIterator &other) const { return !(*this == other); };
    };


    template<typename TFilter>
    class EntityView {
    private:
        std::shared_ptr<EntityManager> m_entityManager;

        // Получаем все кортежи типов один раз
        using ResolvedTypes = QueryTypeResolver<typename TFilter::args>;
        using WithTypesTuple = typename GetComponentsOrEmptyTuple<typename ResolvedTypes::With>::type;
        using ExcludeTypesTuple = typename GetComponentsOrEmptyTuple<typename ResolvedTypes::Exclude>::type;
        using AnyTypesTuple = typename GetComponentsOrEmptyTuple<typename ResolvedTypes::Any>::type;
        using TagTypesTuple = typename GetComponentsOrEmptyTuple<typename ResolvedTypes::Tag>::type;

        // Тип базового view, который мы будем создавать
        using BaseViewType = decltype(detail::ViewFactory<WithTypesTuple, ExcludeTypesTuple>::create(*m_entityManager->getRegistry()));

    public:
        explicit EntityView(std::shared_ptr<EntityManager> p_entityManager) : m_entityManager(std::move(p_entityManager)) {
        }

        using iterator = FilteredViewIterator<BaseViewType, WithTypesTuple, AnyTypesTuple, TagTypesTuple>;

        auto begin() {
            auto view = detail::ViewFactory<WithTypesTuple, ExcludeTypesTuple>::create(*m_entityManager->getRegistry());
            return iterator(
                m_entityManager->getRegistry().get(), view.begin(), view.end());
        }

        auto end() {
            auto view = detail::ViewFactory<WithTypesTuple, ExcludeTypesTuple>::create(*m_entityManager->getRegistry());
            return iterator(
                m_entityManager->getRegistry().get(), view.end(), view.end());
        }

        template<typename Func>
        void Each(Func &&p_func) {
            // Простой и эффективный Each, который переиспользует нашу логику итераторов
            for (auto &&tuple_val: *this) {
                std::apply(p_func, std::forward<decltype(tuple_val)>(tuple_val));
            }
        }

        /**
         * @brief Возвращает количество сущностей в представлении.
         * @warning Сложность O(n). Не вызывать в циклах.
         */
        size_t size() const {
            // const_cast нужен, так как begin()/end() не const.
            // Логически операция не меняет состояние, так что это безопасно.
            auto &non_const_this = const_cast<EntityView<TFilter> &>(*this);
            return std::distance(non_const_this.begin(), non_const_this.end());
        }

        /**
         * @brief Предоставляет доступ к сущности по индексу.
         * @return EntityRef для найденной сущности или "нулевой" EntityRef, если индекс вне границ.
         * @warning Сложность O(n). Не использовать для итерации.
         */
        EntityRef operator[](size_t index) {
            auto it = begin();
            auto it_end = end();
            while (index > 0 && it != it_end) {
                --index;
                ++it;
            }

            if (it != it_end) {
                // *it возвращает кортеж (entity, comps...), нам нужен только первый элемент
                entt::entity entity = std::get<0>(*it);
            // DEBUG::Info("PFPFFPFPFP entity = " + std::to_string(EntityUtils::GetEntityId(entity)));

                return EntityRef(entity, m_entityManager);
            }

            DEBUG::Info("PFPFFPFPFP");
            return EntityRef(entt::null, m_entityManager); // Возвращаем невалидный Ref
        }

        /**
         * @brief Создает EntityRef для указанной сущности, если она соответствует фильтру представления.
         * @param entity Идентификатор сущности.
         * @return Валидный EntityRef, если сущность в представлении, иначе "нулевой" EntityRef.
         */
        EntityRef GetRef(entt::entity entity) {
            bool matches_filter = detail::FilterChecker<
                WithTypesTuple,
                ExcludeTypesTuple,
                AnyTypesTuple,
                TagTypesTuple
            >::check(*m_entityManager->getRegistry(), entity);

            if (matches_filter) {
                return EntityRef(entity, m_entityManager);
            }

            return EntityRef(entt::null, m_entityManager);
        }
    };
}
