#pragma once
#include <tuple>
#include <type_traits>
#include <string_view>
#include "EntityIteratorResolver.hpp"
#include <entt/entt.hpp>

#include "Entity.hpp"
#include "ECS/System/SystemMarkers.hpp"

namespace ECS {
    template<typename TFilterArgsTuple>
    struct QueryTypeResolver {
        template<template<typename...> class TMarker, typename TTuple>
        struct FindMarkerInTuple;

        template<template<typename...> class TMarker, typename T, typename... Rest>
        struct FindMarkerInTuple<TMarker, std::tuple<T, Rest...> > {
            using type = typename FindMarkerInTuple<TMarker, std::tuple<Rest...> >::type;
        };

        template<template<typename...> class TMarker, typename... TArgs, typename... Rest>
        struct FindMarkerInTuple<TMarker, std::tuple<TMarker<TArgs...>, Rest...> > {
            using type = TMarker<TArgs...>;
        };

        template<template<typename...> class TMarker>
        struct FindMarkerInTuple<TMarker, std::tuple<> > {
            using type = void;
        };

        using With = typename FindMarkerInTuple<ECS::With, TFilterArgsTuple>::type;
        using Exclude = typename FindMarkerInTuple<ECS::Exclude, TFilterArgsTuple>::type;
        using Any = typename FindMarkerInTuple<ECS::Any, TFilterArgsTuple>::type;
        using Tag = typename FindMarkerInTuple<ECS::Tag, TFilterArgsTuple>::type;
        using Shared = typename FindMarkerInTuple<ECS::Shared, TFilterArgsTuple>::type;
    };

    // // Restore this template
    // template<typename TTuple>
    // struct GetComponentsOrEmptyTuple;
    //
    // // Restore this specialization
    // template<template<typename...> class TMarker, typename... TArgs>
    // struct GetComponentsOrEmptyTuple<TMarker<TArgs...>> {
    //     using type = std::tuple<TArgs...>;
    // };

    template<>
    struct GetComponentsOrEmptyTuple<void> {
        using type = std::tuple<>;
    };

    template<typename TTuple>
    struct ExtractComponentTuple {
        using type = TTuple;
    };

    template<typename... Args>
    struct ExtractComponentTuple<std::tuple<double, const ECS::SystemState &, ECS::Entity, Args...> > {
        using type = std::tuple<std::decay_t<Args>...>;
    };

    template<typename... Args>
    struct ExtractComponentTuple<std::tuple<double, const ECS::SystemState &, Args...> > {
        using type = std::tuple<std::decay_t<Args>...>;
    };

    template<typename... Args>
    struct ExtractComponentTuple<std::tuple<double, Args...> > {
        using type = std::tuple<std::decay_t<Args>...>;
    };

    template<typename... Args>
    struct ExtractComponentTuple<std::tuple<const ECS::SystemState &, Args...> > {
        using type = std::tuple<std::decay_t<Args>...>;
    };

    template<typename T1, typename... Args>
    struct ExtractComponentTuple<std::tuple<T1, Args...> > {
        using type = std::tuple<std::decay_t<T1>, std::decay_t<Args>...>;
    };

    template<typename T>
    struct ComponentReference {
        using type = T&;
    };

    template<typename T>
    struct ComponentReference<const T> {
        using type = const T&;
    };

    template<typename T>
    struct ComponentReference<T&> {
        using type = T&;
    };

    template<typename T>
    struct ComponentReference<const T&> {
        using type = const T&;
    };

    template<typename TTuple>
    struct ConvertTupleToReferenceTuple;

    template<typename... TArgs>
    struct ConvertTupleToReferenceTuple<std::tuple<TArgs...>> {
        using type = std::tuple<typename ComponentReference<TArgs>::type...>;
    };

    // Новая, более надёжная логика для построения ожидаемой сигнатуры
    template<typename TFuncArgsTuple, typename TFilterArgsTuple>
    struct ExpectedSignatureBuilder {
    private:
        using WithType = typename QueryTypeResolver<TFilterArgsTuple>::With;
        using AnyType = typename QueryTypeResolver<TFilterArgsTuple>::Any;
        using WithComponents = typename GetComponentsOrEmptyTuple<WithType>::type;
        using AnyComponents = typename GetComponentsOrEmptyTuple<AnyType>::type;
        using FilteredComponents = decltype(std::tuple_cat(std::declval<WithComponents>()));

        // Now, we create the expected component tuple with references
        using ExpectedComponentTuple = typename ConvertTupleToReferenceTuple<FilteredComponents>::type;

        // Core fix: Always include the mandatory base types in the expected signature.
        using ExpectedBaseTuple = std::tuple<double, const ECS::SystemState &, Entity>;

    public:
        // The expected full signature must contain the mandatory arguments plus the components from the filter.
        using ExpectedFullTuple = decltype(
            std::tuple_cat(
                std::declval<ExpectedBaseTuple>(),
                std::declval<ExpectedComponentTuple>()
            )
        );
    };

    template<typename TFuncArgsTuple, typename TFilterArgsTuple>
    struct EntityQueryMethodSignatureValidator {
        using ActualComponentsInSignature = typename ExtractComponentTuple<TFuncArgsTuple>::type;
        using WithType = typename QueryTypeResolver<TFilterArgsTuple>::With;
        using AnyType = typename QueryTypeResolver<TFilterArgsTuple>::Any;
        using WithComponents = typename GetComponentsOrEmptyTuple<WithType>::type;
        using AnyComponents = typename GetComponentsOrEmptyTuple<AnyType>::type;
        using FilteredComponents = decltype(std::tuple_cat(std::declval<WithComponents>(),
                                                           std::declval<AnyComponents>()));

        static constexpr bool value = std::is_same_v<ActualComponentsInSignature, FilteredComponents>;
    };

    template<typename TTuple>
    struct DecayTuple;

    // This is the correct specialization that handles any tuple,
    // including those with references and const qualifiers.
    template<typename... TArgs>
    struct DecayTuple<std::tuple<TArgs...> > {
        using type = std::tuple<std::decay_t<TArgs>...>;
    };


    // // Add this new struct to your EntityQueryMethodSignatureValidator.hpp file
    // // It's a simplified validator that only checks for component types, ignoring optional arguments
    // template <typename TFuncArgsTuple, typename TFilterArgsTuple>
    // struct EntityViewMethodSignatureValidator {
    //     using WithType = typename QueryTypeResolver<TFilterArgsTuple>::With;
    //     using ExcludeType = typename QueryTypeResolver<TFilterArgsTuple>::Exclude;
    //     using AnyType = typename QueryTypeResolver<TFilterArgsTuple>::Any;
    //     using WithComponents = typename GetComponentsOrEmptyTuple<WithType>::type;
    //     using AnyComponents = typename GetComponentsOrEmptyTuple<AnyType>::type;
    //     using FilteredComponents = decltype(std::tuple_cat(std::declval<WithComponents>(), std::declval<AnyComponents>()));
    //
    //     static constexpr bool value = std::is_same_v<typename DecayTuple<TFuncArgsTuple>::type, FilteredComponents>;
    // };
    template<typename TFuncArgsTuple, typename TFilterArgsTuple>
    struct EntityViewMethodSignatureValidator {
        static constexpr bool value = std::is_same_v<typename DecayTuple<TFuncArgsTuple>::type, TFilterArgsTuple>;
    };

    template<typename TSystem, bool IsValid>
    struct SignatureValidationHelper;

    template<typename TSystem>
    struct SignatureValidationHelper<TSystem, true> {
        static void validate() {
        }
    };

    template<typename TSystem>
    struct SignatureValidationHelper<TSystem, false> {
        template<typename ActualSig, typename ExpectedSig>
        static void validate() {
            static_assert(false, "Invalid Update method signature.");
        }
    };
}
