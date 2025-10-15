#pragma once

#include <vector>
#include <cstddef>
#include <entt/entt.hpp> // Include entt for metadata registration
#include "ComponentMacros.hpp"

    // Base template for component metadata.
    // By default, it has no implementation, forcing specializations.

    template<typename T>
    struct ComponentMetadata;// {
        // You can use a static_assert here to enforce a specialization
        // static_assert(!std::is_same_v<T, T>, "Component must have a specialized metadata struct.");
    // };

#define COMPONENT_METADATA() \
UNIQUE_VAR_NAME(s_componentMetadata_)();

// #include <entt/entt.hpp>
// #include <vector>
//
// #include <entt/entt.hpp>
// #include <vector>
//
//     // Макрос для генерации уникального имени переменной

//
//     // The recursive macro expansion pattern
// #define REGISTER_FIELD_HELPER(ComponentType, Factory, field) \
// Factory.data<&ComponentType::field>(MetaPropertyNamesMap::Register(#field));
//
//     // Main recursive macro to register fields
// #define REGISTER_FIELDS_VA(ComponentType, Factory, ...) \
// EXPAND_FIELDS_IMPL(ComponentType, Factory, __VA_ARGS__)
//
//     // Internal helper for recursion
// #define EXPAND_FIELDS_IMPL(ComponentType, Factory, field, ...) \
// REGISTER_FIELD_HELPER(ComponentType, Factory, field) \
// EXPAND_IF_HAS_MORE_FIELDS(ComponentType, Factory, __VA_ARGS__)
//
//     // Base case macro to stop recursion
// #define EXPAND_IF_HAS_MORE_FIELDS(...) EXPAND_IMPL_(__VA_ARGS__)
// #define EXPAND_IMPL_(ComponentType, Factory, Field) REGISTER_FIELD_HELPER(ComponentType, Factory, Field)
// #define EXPAND_IMPL_NO_FIELDS(...)
//
//     // New macro to register the constructor
// #define REGISTER_CTOR(Factory, ComponentType, ...) \
// Factory.ctor<__VA_ARGS__>(); \
// REGISTER_FIELDS_VA(ComponentType, Factory, __VA_ARGS__);
//
//     // The main macro to be used
// #define REGISTER_COMPONENT_METADATA(ComponentType, ...) \
// static struct ComponentType##_Registrar { \
// ComponentType##_Registrar() { \
// auto factory = entt::meta_factory<ComponentType>(); \
// factory.type(entt::hashed_string(ECS::iComponent<ComponentType>::id.data())); \
// REGISTER_CTOR(factory, ComponentType, __VA_ARGS__); \
// REGISTER_FIELDS_VA(ComponentType, factory, __VA_ARGS__); \
// } \
// } UNIQUE_VAR_NAME(s_metadata_registrar);
//
