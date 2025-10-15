#pragma once

#include "ECS/Component/ComponentMetadataRegistrar.hpp"
#include "ECS/components/RectTransform.hpp"

static ECS::ComponentMetadataRegistrar<
    ECS::RectTransform,
    entt::type_list<Math::vec2, Math::vec2>,
    &ECS::RectTransform::size,
    &ECS::RectTransform::position
> COMPONENT_METADATA();
