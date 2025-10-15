#pragma once

#include "Gameplay/components/ScreenPosition.hpp"
#include "ECS/Component/ComponentMetadata.hpp"
#include "ECS/Component/ComponentMetadataRegistrar.hpp"

template<>
struct ComponentMetadata<Gameplay::ScreenPosition> {
    using Registrar = ECS::ComponentMetadataRegistrar<
        Gameplay::ScreenPosition,
        entt::type_list<float, float>,
        &Gameplay::ScreenPosition::x,
        &Gameplay::ScreenPosition::y
    >;
};

