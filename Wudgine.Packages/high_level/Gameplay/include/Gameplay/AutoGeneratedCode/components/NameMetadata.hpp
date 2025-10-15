#pragma once

#include "Gameplay/components/Name.hpp"
#include "ECS/meta/MetaPropertyNamesMap.hpp"
#include "ECS/Component/ComponentMetadata.hpp"

namespace Gameplay {

    template<>
    struct ComponentMetadata<Name> {

        static std::vector<std::size_t> GetOffsets() {
            return { offsetof(Name, value) };
        }

        static void RegisterMeta() {
            entt::meta_factory<Name>()
                    .type(entt::hashed_string("Gameplay::Name"))
                    .ctor<>()
                    .ctor<std::string>()
                    .data<&Name::value>(ECS::MetaPropertyNamesMap::Register("value"));
        }
    };
}