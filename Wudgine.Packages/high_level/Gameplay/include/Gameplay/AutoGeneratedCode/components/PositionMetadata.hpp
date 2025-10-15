#pragma once

#include "Gameplay/components/Position.hpp"
#include "ECS/Component/ComponentMetadata.hpp"
#include "ECS/Component/ComponentMetadataRegistrar.hpp"

template<>
struct ComponentMetadata<Gameplay::Position> {
    using Registrar = ECS::ComponentMetadataRegistrar<
        Gameplay::Position,
        entt::type_list<float, float, float>,
        &Gameplay::Position::x,
        &Gameplay::Position::y,
        &Gameplay::Position::z
    >;
};