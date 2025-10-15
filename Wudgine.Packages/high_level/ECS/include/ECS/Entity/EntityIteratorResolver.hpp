#pragma once

#include <entt/entt.hpp>
#include <tuple>
#include <type_traits>
#include <utility>

#include "Entity.hpp"
#include "ECS/components/LinkedEntityGroup.hpp"
#include "Utils/EntityUtils.hpp"

namespace ECS {

    template <typename TMarker, typename = void>
    struct GetComponentsOrEmptyTuple {
        using type = std::tuple<>;
    };

    template <template <typename...> class TMarker, typename... TArgs>
    struct GetComponentsOrEmptyTuple<TMarker<TArgs...>> {
        using type = std::tuple<TArgs...>;
    };

    template <typename T>
    struct AnyChecker;

    template <template <typename...> class TMarker, typename... TArgs>
    struct AnyChecker<TMarker<TArgs...>> {
        template <typename TRegistry, typename TEntity>
        static bool check(TRegistry* p_registry, TEntity entity) {
            return p_registry->template any_of<TArgs...>(entity);
        }
    };

    template <typename T>
    struct TagChecker;

    template <template <typename...> class TMarker, typename... TArgs>
    struct TagChecker<TMarker<TArgs...>> {
        template <typename TRegistry, typename TEntity>
        static bool check(TRegistry* p_registry, TEntity entity) {
            return p_registry->template all_of<TArgs...>(entity);
        }
    };


    // Вспомогательный класс для развертывания кортежа без создания объектов
    template <typename TTuple>
    struct ResolverHelper;

    template <template <typename...> class TTuple, typename... TArgs>
    struct ResolverHelper<TTuple<TArgs...>> {
        template <typename Func, typename ExcludeTuple, typename AnyTuple, typename TagTuple, typename Registry>
        static void Resolve(Registry* p_registry, Func&& p_func) {
            if constexpr (std::tuple_size_v<TTuple<TArgs...>> > 0) {
                auto view = p_registry->template view<std::remove_reference_t<TArgs>...>(entt::exclude_t<ExcludeTuple>{});

                if constexpr (std::tuple_size_v<AnyTuple> > 0 || std::tuple_size_v<TagTuple> > 0) {
                    view.each([&](auto&&... args) {
                        entt::entity entity = std::get<0>(std::forward_as_tuple(args...));
                        bool any_check = true;
                        if constexpr (std::tuple_size_v<AnyTuple> > 0) {
                            any_check = AnyChecker<AnyTuple>::check(p_registry, entity);
                        }
                        bool tag_check = true;
                        if constexpr (std::tuple_size_v<TagTuple> > 0) {
                            tag_check = TagChecker<TagTuple>::check(p_registry, entity);
                        }
                        if (any_check && tag_check) {
                            p_func(std::forward<decltype(args)>(args)...);
                        }
                    });
                } else {
                    view.each(std::forward<Func>(p_func));
                }
            } else {
                auto view = p_registry->template view<entt::entity>(entt::exclude_t<ExcludeTuple>{});
                view.each(std::forward<Func>(p_func));
            }
        }
    };

    template<
        typename WithMarker,
        typename WithoutMarker,
        typename AnyMarker,
        typename TagMarker,
        typename SharedMarker
    >
    struct EntityIteratorResolver {
        template<typename Func>
        static void Resolve(entt::registry* p_registry, Func&& p_func) {

            using WithTypesTuple = typename GetComponentsOrEmptyTuple<WithMarker>::type;
            using ExcludeTypesTuple = typename GetComponentsOrEmptyTuple<WithoutMarker>::type;
            using AnyTypesTuple = typename GetComponentsOrEmptyTuple<AnyMarker>::type;
            using TagTypesTuple = typename GetComponentsOrEmptyTuple<TagMarker>::type;

            // Вызываем вспомогательный класс, передавая ему типы, а не объекты.
            ResolverHelper<WithTypesTuple>::template Resolve<Func, ExcludeTypesTuple, AnyTypesTuple, TagTypesTuple, entt::registry>(p_registry, std::forward<Func>(p_func));
        }
    };
}
