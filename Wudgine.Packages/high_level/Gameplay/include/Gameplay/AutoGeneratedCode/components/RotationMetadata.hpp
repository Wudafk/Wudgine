#pragma once

#include "Gameplay/components/Rotation.hpp"
#include "ECS/Component/ComponentMetadataRegistrar.hpp"
#include "ECS/Component/ComponentMetadata.hpp"

// namespace Gameplay {
//     template<>
//     struct ComponentMetadata<Rotation> {
//         static std::vector<std::size_t> GetOffsets() {
//             return {offsetof(Gameplay::Rotation, value)};
//         }
//
//         static void RegisterMeta() {
//             entt::meta_factory<Rotation>()
//                     .type(entt::hashed_string("Gameplay::Rotation"))
//                     .data<&Rotation::value>(MetaPropertyNamesMap::Register("value"));
//         }
//     };
// }

// static ECS::ComponentMetadataRegistrar<
//     Gameplay::Rotation,
//     entt::type_list<float, float, float, float>,
//     &Gameplay::Rotation::value
// > COMPONENT_METADATA();
