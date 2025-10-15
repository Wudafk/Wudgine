#pragma once

#include "ECS/Component/ComponentMetadata.hpp"
#include "ECS/Component/ComponentMetadataRegistrar.hpp"
#include "ECS/components/Parent.hpp"

// namespace ECS {
//     template<>
//     struct ComponentMetadata<ECS::Parent> {
//         static std::array<std::size_t, 1> GetOffsets() {
//             return {
//                 offsetof(Parent, parentEntityId)
//             };
//         }
//
//         static void RegisterMeta() {
//             entt::meta_factory<ECS::Parent>()
//                     .type(entt::hashed_string("ECS::Parent"))
//                     .ctor<ECS::Entity>()
//                     .data<&Parent::parentEntityId>(MetaPropertyNamesMap::Register("parentEntityId"));
//         }
//     };
// }


static ECS::ComponentMetadataRegistrar<
    ECS::Parent,
    entt::type_list<ECS::Entity>,
    &ECS::Parent::parentEntityId
> COMPONENT_METADATA();